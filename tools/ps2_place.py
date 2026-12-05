import hashlib
import struct
from dataclasses import dataclass, field
from difflib import SequenceMatcher
from pathlib import Path

R_MIPS_26 = 4
R_MIPS_HI16 = 5
R_MIPS_LO16 = 6
R_MIPS_GPREL16 = 7
R_MIPS_LITERAL = 8
FIELD_MASKS = {
    R_MIPS_26: 0xFC000000,
    R_MIPS_HI16: 0xFFFF0000,
    R_MIPS_LO16: 0xFFFF0000,
    R_MIPS_GPREL16: 0xFFFF0000,
    R_MIPS_LITERAL: 0xFFFF0000,
}
SHT_SYMTAB = 2
SHT_NOBITS = 8
SHT_REL = 9
STT_FUNC = 2
STB_LOCAL = 0
SPECIAL_SHNDX = (0, 0xFFF1, 0xFFF2)
PT_LOAD = 1
PF_X = 1


@dataclass
class Symbol:
    name: str
    value: int
    size: int
    kind: int
    bind: int
    shndx: int


@dataclass
class Section:
    name: str
    sh_type: int
    data: bytes
    relocs: list = field(default_factory=list)


@dataclass
class Function:
    name: str
    local: bool
    words: list
    mask: list
    calls: list

    @property
    def size(self) -> int:
        return len(self.words) * 4


@dataclass
class Placement:
    function: Function
    address: int | None
    exact: bool
    score: float
    note: str = ""


def read_object(path: Path) -> tuple:
    data = path.read_bytes()
    shoff = struct.unpack_from("<I", data, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    headers = [struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]

    def text_at(buffer: bytes, offset: int) -> str:
        return buffer[offset:buffer.index(b"\0", offset)].decode("latin-1")

    names = data[headers[shstrndx][4]:headers[shstrndx][4] + headers[shstrndx][5]]
    sections = [
        Section(text_at(names, h[0]) if i else "", h[1], b"" if h[1] == SHT_NOBITS else data[h[4]:h[4] + h[5]])
        for i, h in enumerate(headers)
    ]
    symbols = []
    for h in headers:
        if h[1] != SHT_SYMTAB:
            continue
        strings = data[headers[h[6]][4]:headers[h[6]][4] + headers[h[6]][5]]
        for offset in range(h[4], h[4] + h[5], 16):
            st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", data, offset)
            symbols.append(Symbol(text_at(strings, st_name), st_value, st_size, st_info & 0xF, st_info >> 4, st_shndx))
    for h in headers:
        if h[1] != SHT_REL:
            continue
        for offset in range(h[4], h[4] + h[5], 8):
            r_offset, r_info = struct.unpack_from("<II", data, offset)
            sections[h[7]].relocs.append((r_offset, r_info & 0xFF, r_info >> 8))
    return sections, symbols


def object_functions(path: Path) -> list:
    sections, symbols = read_object(path)
    defined = [s for s in symbols if s.kind == STT_FUNC and s.shndx not in SPECIAL_SHNDX and s.size > 0]
    functions = []
    for symbol in sorted(defined, key=lambda s: (s.shndx, s.value)):
        section = sections[symbol.shndx]
        raw = section.data[symbol.value:symbol.value + symbol.size]
        words = list(struct.unpack(f"<{len(raw) // 4}I", raw[:len(raw) // 4 * 4]))
        mask = [0xFFFFFFFF] * len(words)
        calls = []
        for r_offset, r_type, r_symbol in section.relocs:
            if not symbol.value <= r_offset < symbol.value + symbol.size or r_type not in FIELD_MASKS:
                continue
            index = (r_offset - symbol.value) // 4
            mask[index] &= FIELD_MASKS[r_type]
            target = symbols[r_symbol]
            if r_type == R_MIPS_26 and target.name and target.kind == STT_FUNC:
                calls.append((index, target.name))
        functions.append(Function(symbol.name, symbol.bind == STB_LOCAL, words, mask, calls))
    return functions


class RetailImage:
    def __init__(self, path: Path, sha1: str):
        raw = path.read_bytes()
        digest = hashlib.sha1(raw).hexdigest()
        if digest != sha1:
            raise ValueError(f"{path}: SHA-1 {digest}, expected {sha1}")
        phoff = struct.unpack_from("<I", raw, 0x1C)[0]
        phentsize, phnum = struct.unpack_from("<HH", raw, 0x2A)
        self.segments = []
        for i in range(phnum):
            p_type, p_offset, p_vaddr, _, p_filesz, _, p_flags, _ = struct.unpack_from("<IIIIIIII", raw, phoff + i * phentsize)
            if p_type == PT_LOAD and p_flags & PF_X and p_filesz:
                self.segments.append((p_vaddr, raw[p_offset:p_offset + p_filesz]))

    def words(self, address: int, count: int) -> list | None:
        for base, body in self.segments:
            start = address - base
            if 0 <= start and start + count * 4 <= len(body) and start % 4 == 0:
                return list(struct.unpack_from(f"<{count}I", body, start))
        return None

    def candidates(self, function: Function, low: int | None, high: int | None) -> list:
        full = [i for i, m in enumerate(function.mask) if m == 0xFFFFFFFF][:16]
        if not full:
            return []
        anchor = min(full, key=lambda i: sum(body.count(struct.pack("<I", function.words[i])) for _, body in self.segments))
        needle = struct.pack("<I", function.words[anchor])
        found = []
        for base, body in self.segments:
            offset = body.find(needle)
            while offset != -1:
                address = base + offset - anchor * 4
                inside = (low is None or address >= low) and (high is None or address + function.size <= high)
                if offset % 4 == 0 and address % 4 == 0 and inside and self.matches(function, address):
                    found.append(address)
                offset = body.find(needle, offset + 1)
        return found

    def matches(self, function: Function, address: int) -> bool:
        retail = self.words(address, len(function.words))
        if retail is None:
            return False
        return all((r & m) == (w & m) for r, w, m in zip(retail, function.words, function.mask))

    def score(self, function: Function, address: int) -> float:
        retail = self.words(address, len(function.words))
        if retail is None:
            return 0.0
        ours = [w & m for w, m in zip(function.words, function.mask)]
        theirs = [r & m for r, m in zip(retail, function.mask)]
        return 100.0 * SequenceMatcher(None, ours, theirs, autojunk=False).ratio()


def call_target(word: int, address: int) -> int:
    return ((address + 4) & 0xF0000000) | ((word & 0x03FFFFFF) << 2)


def place_unit(functions: list, image: RetailImage, pins: dict) -> list:
    addresses = {f.name: pins[f.name] for f in functions if f.name in pins}
    for i, function in enumerate(functions):
        if function.name in addresses:
            continue
        before = [addresses[f.name] + f.size for f in functions[:i] if f.name in addresses]
        after = [addresses[f.name] for f in functions[i + 1:] if f.name in addresses]
        low = max(before) if before else None
        high = min(after) if after else None
        found = image.candidates(function, low, high) if before or after else []
        if len(found) != 1:
            found = image.candidates(function, None, None)
        if len(found) == 1:
            addresses[function.name] = found[0]
    return [check(f, addresses.get(f.name), image, {**pins, **addresses}) for f in functions]


def check(function: Function, address: int | None, image: RetailImage, known: dict) -> Placement:
    if address is None:
        return Placement(function, None, False, 0.0, "not located")
    if not image.matches(function, address):
        return Placement(function, address, False, image.score(function, address))
    retail = image.words(address, len(function.words))
    for index, callee in function.calls:
        if callee in known and call_target(retail[index], address + index * 4) != known[callee]:
            return Placement(function, address, False, 100.0, f"call to {callee} differs")
    return Placement(function, address, True, 100.0)
