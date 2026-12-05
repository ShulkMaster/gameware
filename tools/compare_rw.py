#!/usr/bin/env python3
import argparse
import importlib.util
import json
import os
import re
import shlex
import subprocess
import sys
from pathlib import Path

from check_rw import POISONED_INCLUDES, check_macros, fail

RW_VERSIONS = {"GMKE5D": "3.2.0.0", "GQNE5D": "3.6.0.3", "SLUS_208.81": "3.6.0.3"}
SELECTORS = {
    "GMKE5D": ["-DGW_RW_VERSION=0x32000", "-DGW_PLATFORM_GCN"],
    "GQNE5D": ["-DGW_RW_VERSION=0x36003", "-DGW_PLATFORM_GCN"],
    "SLUS_208.81": ["-DGW_RW_VERSION=0x36003", "-DGW_PLATFORM_PS2"],
}
SELECTOR_FLAG = "-DGW_"
CATEGORY = "renderware"
SUBMODULE = "extern/gameware"
SYMBOL_RE = re.compile(r"^(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // type:(\w+)(?: size:0x([0-9A-Fa-f]+))?")
SPLIT_UNIT_RE = re.compile(r"^(\S[^:]*):\s*$")
SPLIT_RANGE_RE = re.compile(r"^\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)")
DRIVE_RE = re.compile(r"^[A-Za-z]:/")
PS2_BUILDS = {"GQNE5D": "SLUS_208.81"}
PS2_COMPILER = "mwcps2-3.0b52-030722"
PS2_DROP = {"-proc", "-align", "-fp", "-fp_contract", "-common", "-sym", "-maxerrors", "-opt"}
PS2_DROP_BARE = {"-multibyte"}
PS2_PINS = {
    "SLUS_208.81": {
        "_rwColorOpen": 0x1A7D30,
        "_rwColorClose": 0x1A7D50,
        "_rwErrorOpen": 0x1A7D70,
        "_rwErrorClose": 0x1A7DB0,
        "RwErrorSet": 0x1A7DD0,
        "RwErrorGet": 0x1A7E40,
        "_rwerror": 0x1A7E90,
        "RwOsGetFileInterface": 0x1A7ED0,
        "rwfexist": 0x1A7EE0,
        "_rwFileSystemOpen": 0x1A7F30,
        "_rwFileSystemClose": 0x1A7FF0,
        "_rwPluginRegistryAddPluginStream": 0x1AB810,
        "_rwPluginRegistryAddPlgnStrmlwysCB": 0x1AB870,
        "_rwPluginRegistryAddPlgnStrmRightsCB": 0x1AB8C0,
        "_rwPluginRegistryReadDataChunks": 0x1AB910,
        "_rwPluginRegistryInvokeRights": 0x1ABB00,
        "_rwPluginRegistryGetSize": 0x1ABB80,
        "_rwPluginRegistrySkipDataChunks": 0x1ABC10,
        "_rwPluginRegistryOpen": 0x1ABCE0,
        "rwDestroyEntry": 0x1ABD40,
        "_rwPluginRegistryClose": 0x1ABD80,
        "PluginDefaultConstructor": 0x1ABEC0,
        "PluginDefaultDestructor": 0x1ABED0,
        "PluginDefaultCopy": 0x1ABEE0,
        "_rwPluginRegistryGetPluginOffset": 0x1ABEF0,
        "_rwPluginRegistryAddPlugin": 0x1ABF40,
        "_rwPluginRegistryInitObject": 0x1AC250,
        "_rwPluginRegistryDeInitObject": 0x1AC300,
        "_rwChunkGroupOpen": 0x1ACBB0,
        "_rwChunkGroupClose": 0x1ACC40,
        "RwBBoxCalculate": 0x1AD4C0,
        "_rwObjectHasFrameSetFrame": 0x1B31E0,
        "_rwObjectHasFrameReleaseFrame": 0x1B3250,
        "_rwRenderPipelineOpen": 0x1CEE60,
        "_rwRenderPipelineClose": 0x1CEE90,
        "_rwPipeAttach": 0x1CEEC0,
        "_rwPipeInitForCamera": 0x1CEED0,
        "_rpSectorOpen": 0x1D7330,
        "_rpSectorClose": 0x1D7350,
        "RpWorldSectorRegisterPlugin": 0x1D7370,
        "RpWorldSectorRegisterPluginStream": 0x1D73A0,
    },
}


class Host:
    def __init__(self, root: Path, version: str):
        self.root = root
        self.version = version
        objdiff = root / "objdiff.json"
        if not objdiff.is_file():
            fail(f"{root}: no objdiff.json; run configure.py in the host first")
        self.units = {}
        for unit in json.loads(objdiff.read_text())["units"]:
            if CATEGORY not in unit.get("metadata", {}).get("progress_categories", []):
                continue
            key = unit["name"].rsplit("/", 1)[-1]
            if key in self.units:
                fail(f"{root}: two RenderWare units named {key}")
            self.units[key] = unit
        self.symbols = self.read_symbols()
        self.splits = self.read_splits()

    def path(self, relative: str) -> Path:
        return self.root / relative

    def tool(self, name: str) -> str:
        return str(self.path(f"build/tools/{name}"))

    def read_symbols(self) -> dict:
        symbols = {}
        path = self.path(f"config/{self.version}/symbols.txt")
        for line in path.read_text().splitlines():
            match = SYMBOL_RE.match(line)
            if match:
                name, section, address, kind, size = match.groups()
                symbols.setdefault(name, []).append((section, int(address, 16), kind, int(size or "0", 16)))
        return symbols

    def read_splits(self) -> list:
        ranges = []
        unit = None
        for line in self.path(f"config/{self.version}/splits.txt").read_text().splitlines():
            head = SPLIT_UNIT_RE.match(line)
            if head:
                unit = head.group(1)
                continue
            span = SPLIT_RANGE_RE.match(line)
            if span and unit and unit != "Sections":
                ranges.append((unit, span.group(1), int(span.group(2), 16), int(span.group(3), 16)))
        return ranges

    def locate(self, name: str) -> str:
        found = []
        for section, address, _, _ in self.symbols.get(name, []):
            owner = next(
                (unit for unit, sec, start, end in self.splits if sec == section and start <= address < end),
                "unsplit",
            )
            found.append(f"{owner} @ 0x{address:08X}")
        return ", ".join(found) if found else "absent from symbols.txt"

    def command(self, unit: dict) -> list:
        lines = subprocess.run(
            ["ninja", "-t", "commands", unit["base_path"]],
            cwd=self.root, capture_output=True, text=True, check=True,
        ).stdout.strip().splitlines()
        if not lines:
            fail(f"{self.root}: no build command for {unit['base_path']}")
        return shlex.split(lines[-1].split(" && ")[0])

    def template(self) -> tuple:
        for unit in self.units.values():
            if unit.get("base_path"):
                return unit, self.command(unit)
        fail(f"{self.root}: no RenderWare unit with a build command")


def host_flags(command: list) -> tuple:
    kept = []
    i = 0
    while i < len(command):
        arg = command[i]
        if arg in ("-c", "-o"):
            i += 2
            continue
        if arg == "-i" and command[i + 1].startswith(SUBMODULE):
            i += 2
            continue
        if arg != "-MMD" and not arg.startswith(SELECTOR_FLAG):
            kept.append(arg)
        i += 1
    last_include = max((i for i, arg in enumerate(kept) if arg == "-i"), default=len(kept) - 1)
    return kept[: last_include + 2], kept[last_include + 2 :]


def compiler_args(command: list, include: Path, version: str, extra: list) -> list:
    head, tail = host_flags(command)
    return [*head, "-i", str(include), *tail, *SELECTORS[version], *extra]


def read_deps(d_file: Path, host: Path) -> list:
    text = d_file.read_text().replace("\\\n", " ")
    _, _, rest = text.partition(": ")
    paths = []
    for raw in rest.split():
        path = raw.replace("\\", "/")
        if DRIVE_RE.match(path):
            path = path[2:]
        paths.append((host / path).resolve())
    return paths


def poisoned(deps: list, host: Path, version: str) -> list:
    roots = [(host / p).resolve() for p in POISONED_INCLUDES[version]]
    return [str(dep) for dep in deps if any(dep.is_relative_to(root) for root in roots)]


def compile_error(output: str) -> str:
    lines = [line.strip("# \r") for line in output.splitlines()]
    for i, line in enumerate(lines):
        if line.startswith("Error:") and i + 1 < len(lines):
            origin = next((x for x in reversed(lines[:i]) if x.startswith("In:")), "In: ?")
            where = next((x for x in reversed(lines[:i]) if x[:1].isdigit()), "")
            return f"{Path(origin[3:].strip().replace(chr(92), '/')).name}:{where}: {lines[i + 1]}"
    return " / ".join(line for line in lines if line)[-300:]


def source_units(tree: Path, wanted: list) -> list:
    units = sorted(p.stem for p in (tree / "src").glob("*.c"))
    if not wanted:
        return units
    missing = [u for u in wanted if u not in units]
    if missing:
        fail(f"{tree.name}/src has no {', '.join(missing)}")
    return wanted


def source_names(tree: Path, args) -> list:
    if not args.source:
        return source_units(tree, args.units)
    if len(args.units) != 1:
        fail("--source needs exactly one unit")
    return args.units


def objdiff_json(objdiff: str, args: list) -> dict:
    result = subprocess.run([objdiff, *args], capture_output=True, text=True)
    if result.returncode != 0:
        fail(f"objdiff-cli {' '.join(args)}:\n{result.stderr}")
    return json.loads(result.stdout)


def measure(value: dict, total: str, percent: str) -> float:
    if not int(value.get(total, 0)):
        return 100.0
    return float(value.get(percent, 0.0))


def resolve_tree(gameware: Path, name: str) -> Path:
    tree = (gameware / name).resolve() if name else gameware
    if not (tree / "src").is_dir() or not (tree / "include").is_dir():
        fail(f"{tree} has no src/ and include/")
    return tree


def compare(args) -> None:
    gameware = args.gameware.resolve()
    host_root = args.host.resolve()
    errors = check_macros(gameware)
    if errors:
        fail("macro ban:\n  " + "\n  ".join(errors))
    tree = resolve_tree(gameware, args.tree)
    host = Host(host_root, args.version)
    out = gameware / "build" / "compare" / args.version
    out.mkdir(parents=True, exist_ok=True)
    extra = shlex.split(args.cflags)
    if args.platform == "ps2":
        compare_ps2(args, gameware, host, tree, extra)
        return

    rows = []
    details = []
    project_units = []
    for name in source_names(tree, args):
        unit = host.units.get(name)
        target = host.path(unit["target_path"]) if unit and unit.get("target_path") else None
        if unit and unit.get("base_path"):
            flags_from, command = name, host.command(unit)
        else:
            template, command = host.template()
            flags_from = template["name"].rsplit("/", 1)[-1]
        source = args.source.resolve() if args.source else tree / "src" / f"{name}.c"
        cmd = [*compiler_args(command, tree / "include", args.version, extra), "-MMD", "-c", str(source), "-o", str(out)]
        obj = out / f"{source.stem}.o"
        obj.unlink(missing_ok=True)
        build = subprocess.run(cmd, cwd=host_root, capture_output=True, text=True)
        if build.returncode != 0:
            rows.append((name, unit["name"] if unit else "-", "compile error", []))
            details.append(f"{name}: compile error ({flags_from} flags): {compile_error(build.stdout + build.stderr)}")
            continue
        bad = poisoned(read_deps(out / f"{source.stem}.d", host_root), host_root, args.version)
        if bad:
            fail(f"{name}: includes poisoned header {', '.join(bad)}")
        if target is None or not target.is_file():
            right = objdiff_json(host.tool("objdiff-cli"), ["diff", "-2", str(obj), "-o", "-", "--format", "json"])
            rows.append((name, "-", "no retail object", []))
            for symbol in right["right"]["symbols"]:
                if "instructions" in symbol:
                    details.append(f"{name}: {symbol['name']}: {host.locate(symbol['name'])}")
            continue
        project_units.append({
            "name": unit["name"],
            "target_path": str(target),
            "base_path": obj.name,
            "metadata": {"source_path": str(source)},
        })
        diff = objdiff_json(
            host.tool("objdiff-cli"),
            ["diff", "-1", str(target), "-2", str(obj), "-o", "-", "--format", "json"],
        )
        extras = [
            s["name"] for s in diff["right"]["symbols"]
            if "instructions" in s and "target_symbol" not in s
        ]
        for symbol in diff["left"]["symbols"]:
            if "instructions" not in symbol:
                continue
            percent = symbol.get("match_percent", 0.0) if "target_symbol" in symbol else None
            if percent != 100.0:
                shown = "missing in source" if percent is None else f"{percent:.2f}%"
                details.append(f"{name}: {symbol['name']} (0x{int(symbol.get('size', 0)):X}) {shown}")
        for symbol in extras:
            details.append(f"{name}: {symbol} not in retail unit; {host.locate(symbol)}")
        rows.append((name, unit["name"], None, extras))

    (out / "objdiff.json").write_text(json.dumps({"min_version": "2.0.0", "units": project_units}, indent=2))
    report = {}
    if project_units:
        subprocess.run(
            [host.tool("objdiff-cli"), "report", "generate", "-p", str(out), "-o", str(out / "report.json")],
            check=True, capture_output=True,
        )
        report = {u["name"]: u for u in json.loads((out / "report.json").read_text())["units"]}

    print(f"## {args.version} RW {RW_VERSIONS[args.version]} ({host_root.name}) vs {tree.name}\n")
    print("| Unit | Retail unit | Code % | Data % | Functions | Exact |")
    print("| --- | --- | ---: | ---: | ---: | --- |")
    for name, retail, status, extras in rows:
        if status:
            print(f"| `{name}` | {retail} | {status} | | | no |")
            continue
        measures = report.get(retail, {}).get("measures", {})
        code = measure(measures, "total_code", "matched_code_percent")
        data = measure(measures, "total_data", "matched_data_percent")
        functions = f"{measures.get('matched_functions', 0)}/{measures.get('total_functions', 0)}"
        exact = "yes" if code == 100.0 and data == 100.0 and not extras else "no"
        print(f"| `{name}` | {retail} | {code:.2f} | {data:.2f} | {functions} | {exact} |")
    if details:
        print("\n" + "\n".join(f"- {line}" for line in details))
    print(f"\nObjects and objdiff project: {out}")


def ps2_flags(command: list, include: Path, ps2_build: str, extra: list) -> list:
    head, tail = host_flags(command)
    flags = [*head, "-i", str(include), *tail]
    out = ["-i", f"config/{ps2_build}/include"]
    i = next(k for k, arg in enumerate(flags) if arg.startswith("-"))
    while i < len(flags):
        arg = flags[i]
        if arg in PS2_DROP:
            i += 2
            continue
        i += 1
        if arg in PS2_DROP_BARE:
            continue
        if arg.startswith("-DVERSION_"):
            arg = "-DVERSION_" + ps2_build.replace(".", "_")
        out.append(arg)
    return [*out, *SELECTORS[ps2_build], *extra]


def load_ps2_cross(path: Path):
    if not path.is_file():
        fail(f"{path}: no ps2_cross.py; pass --ps2-cross")
    spec = importlib.util.spec_from_file_location("ps2_cross", path)
    module = importlib.util.module_from_spec(spec)
    sys.modules["ps2_cross"] = module
    try:
        spec.loader.exec_module(module)
    except ImportError as error:
        fail(f"ps2_cross.py needs the host's PS2 venv ({error}); run this script with <host>/build/venv/bin/python")
    return module


def same_bytes(placement_func, start, image) -> bool:
    if image.end_of(start) - start > placement_func.size:
        return False
    words = image.words_at(start, len(placement_func.words))
    mask = placement_func.mask
    return bool(((words & mask) == (placement_func.words & mask)).all())


def compare_ps2(args, gameware: Path, host: Host, tree: Path, extra: list) -> None:
    ps2_build = PS2_BUILDS.get(args.version)
    if ps2_build is None:
        fail(f"no PS2 retail build known for {args.version}")
    cross = load_ps2_cross(args.ps2_cross or host.root / ".agent-work/tooling/ps2_cross.py")
    tools = cross.Tools.find(args.ps2_compiler)
    image = cross.Ps2Image(host.path(f"orig/{ps2_build}/{ps2_build}"))
    out = gameware / "build" / "compare" / ps2_build
    obj_dir = out / "obj"
    obj_dir.mkdir(parents=True, exist_ok=True)

    units = []
    failed = []
    for name in source_names(tree, args):
        unit = host.units.get(name)
        if not unit or not unit.get("base_path"):
            failed.append((name, f"no {args.version} unit to take flags from"))
            continue
        source = args.source.resolve() if args.source else tree / "src" / f"{name}.c"
        flags = ps2_flags(host.command(unit), tree / "include", ps2_build, extra)
        obj = obj_dir / f"{source.stem}.o"
        deps = obj_dir / f"{source.stem}.d"
        stray = source.with_suffix(".d")
        had_stray = stray.exists()
        obj.unlink(missing_ok=True)
        deps.unlink(missing_ok=True)
        build = subprocess.run(
            [str(tools.wibo), str(tools.mwcc), *flags, "-MMD", "-c", str(source), "-o", str(obj_dir)],
            cwd=host.root, capture_output=True, text=True,
        )
        if not had_stray and stray.exists():
            stray.replace(deps)
        if build.returncode != 0 or not obj.is_file():
            failed.append((name, "compile error: " + compile_error(build.stdout + build.stderr)))
            continue
        bad = poisoned(read_deps(deps, host.root), host.root, args.version)
        if bad:
            fail(f"{name}: includes poisoned header {', '.join(bad)}")
        entry = cross.Unit(unit["name"].split("/", 1)[1], str(source), " ".join(flags), obj)
        entry.sections, entry.syms = cross.read_obj(obj)
        entry.funcs = cross.unit_functions(entry.sections, entry.syms)
        units.append(entry)

    pins = dict(PS2_PINS.get(ps2_build, {}))
    for pin in args.ps2_pin:
        name, _, address = pin.partition("=")
        pins[name] = int(address, 16)
    if pins:
        place = cross.place_unit

        def place_pinned(entry, image, known, min_sim):
            pinned = {cross.key_for(entry, f.name, f.local): pins[f.name] for f in entry.funcs if f.name in pins}
            place(entry, image, {**known, **pinned}, min_sim)

        cross.place_unit = place_pinned
    result = cross.run_pipeline(units, image, tools, out / "place", args.min_sim, "")
    reports = {}
    for label in ("struct", "named"):
        path = out / "place" / f"report_{label}.json"
        if path.is_file():
            reports[label] = {u["name"]: u for u in json.loads(path.read_text()).get("units", [])}

    print(f"\n## {ps2_build} RW {RW_VERSIONS[ps2_build]} ({host.root.name}, {args.ps2_compiler}) vs {tree.name}\n")
    print("| Unit | PS2 range | Struct % | Named % | Functions | Exact |")
    print("| --- | --- | ---: | ---: | ---: | --- |")
    details = []
    scored = {u.name: u for u in result.units}
    for entry in units:
        key = f"main/{entry.name}"
        unit_name = entry.name.rsplit("/", 1)[-1]
        if entry.name not in scored or entry.error or key not in reports.get("struct", {}):
            reason = entry.error or "not located"
            print(f"| `{unit_name}` | - | {reason} | | | no |")
            for func in entry.funcs:
                details.append(f"{unit_name}: {func.name} (0x{func.size:X}) not located")
            continue
        struct = reports["struct"][key]
        named = reports.get("named", {}).get(key, {})
        measures = struct.get("measures", {})
        code = measure(measures, "total_code", "matched_code_percent")
        named_code = measure(named.get("measures", {}), "total_code", "matched_code_percent")
        placed = {p.func.name: p for p in entry.placed}
        missing = [f for f in entry.funcs if f.name not in placed]
        matched = measures.get("matched_functions", 0)
        for func in struct.get("functions", []):
            percent = float(func.get("fuzzy_match_percent", 0.0))
            if percent == 100.0:
                continue
            at = placed.get(func["name"])
            where = f" at 0x{at.start:08X}" if at else ""
            if at and same_bytes(at.func, at.start, image):
                matched += 1
                details.append(f"{unit_name}: {func['name']}{where} bytes equal retail (scorer trims the trailing nop)")
                continue
            details.append(f"{unit_name}: {func['name']} (0x{int(func.get('size', 0)):X}){where} {percent:.2f}%")
        functions = f"{matched}/{len(entry.funcs)}"
        exact = "yes" if matched == len(entry.funcs) and not missing else "no"
        lo, hi = entry.text
        print(f"| `{unit_name}` | 0x{lo:08X}-0x{hi:08X} | {code:.2f} | {named_code:.2f} | {functions} | {exact} |")
        for func in missing:
            details.append(f"{unit_name}: {func.name} (0x{func.size:X}) not located")
        if entry.gaps:
            details.append(f"{unit_name}: {len(entry.gaps)} PS2 functions in range with no source")
    for name, reason in failed:
        print(f"| `{name}` | - | {reason} | | | no |")
    if details:
        print("\n" + "\n".join(f"- {line}" for line in details))
    print(f"\nObjects, placement and reports: {out}")


def m2c(args) -> None:
    gameware = args.gameware.resolve()
    host_root = args.host.resolve()
    host = Host(host_root, args.version)
    unit = host.units.get(args.unit)
    if not unit or not unit.get("target_path"):
        fail(f"{host_root.name} has no retail object for {args.unit}")
    asm = host.path(re.sub(r"/obj/(.*)\.o$", r"/asm/\1.s", unit["target_path"]))
    if not asm.is_file():
        fail(f"{asm}: no split assembly; build the host first")
    m2c_path = args.m2c or os.environ.get("M2C")
    if not m2c_path:
        fail("pass --m2c PATH/m2c.py or set M2C")
    cmd = [sys.executable, m2c_path, "--target", "ppc-mwcc-c"]
    if not args.no_context:
        tree = resolve_tree(gameware, args.tree)
        source = tree / "src" / f"{args.unit}.c"
        if source.is_file():
            out = gameware / "build" / "compare" / args.version
            out.mkdir(parents=True, exist_ok=True)
            template = unit if unit.get("base_path") else host.template()[0]
            pre = [*compiler_args(host.command(template), tree / "include", args.version, []), "-EP", str(source)]
            result = subprocess.run(pre, cwd=host_root, capture_output=True, text=True)
            if result.returncode != 0:
                fail(f"preprocess {source.name}:\n{result.stdout}{result.stderr}")
            context = out / f"{args.unit}.ctx.c"
            context.write_text(result.stdout)
            cmd += ["--context", str(context)]
            print(f"context: {context}", file=sys.stderr)
    for function in args.function:
        cmd += ["-f", function]
    sys.exit(subprocess.run([*cmd, str(asm)]).returncode)


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Build gameware units with a host decomp's compiler and flags and compare them with that host's retail objects."
    )
    parser.add_argument("--gameware", type=Path, default=Path(__file__).resolve().parent.parent)
    sub = parser.add_subparsers(dest="command", required=True)

    diff = sub.add_parser("diff", help="compile units and diff them against the host's retail objects")
    diff.add_argument("version", choices=sorted(POISONED_INCLUDES))
    diff.add_argument("host", type=Path, help="host decomp checkout that splits this version")
    diff.add_argument("units", nargs="*", help="unit names (default: every unit in src/)")
    diff.add_argument("--tree", help="other tree root with src/ and include/ (default: this checkout)")
    diff.add_argument("--cflags", default="", help="flags appended after the host's flags")
    diff.add_argument("--source", type=Path, help="build this file instead of the tree's unit source")
    diff.add_argument("--platform", choices=["gc", "ps2"], default="gc",
                      help="ps2: compile with the PS2 compiler and place the functions in the game's PS2 ELF")
    diff.add_argument("--ps2-compiler", default=PS2_COMPILER)
    diff.add_argument("--ps2-cross", type=Path, help="placement library (default: <host>/.agent-work/tooling/ps2_cross.py)")
    diff.add_argument("--min-sim", type=float, default=0.55, help="PS2: minimum similarity to place a non-exact function")
    diff.add_argument("--ps2-pin", action="append", default=[], metavar="FUNC=0xADDR",
                      help="PS2: known start address of a function (repeatable)")
    diff.set_defaults(run=compare)

    decompile = sub.add_parser("m2c", help="run m2c on the host's retail assembly of one unit")
    decompile.add_argument("version", choices=sorted(POISONED_INCLUDES))
    decompile.add_argument("host", type=Path)
    decompile.add_argument("unit")
    decompile.add_argument("-f", "--function", action="append", default=[])
    decompile.add_argument("--tree", help="other tree root used as type context (default: this checkout)")
    decompile.add_argument("--no-context", action="store_true")
    decompile.add_argument("--m2c", help="path to m2c.py (default: $M2C)")
    decompile.set_defaults(run=m2c)

    args = parser.parse_args()
    args.run(args)


if __name__ == "__main__":
    main()
