# Continuous integration

Two GitHub Actions workflows run in `ShulkMaster/gameware`.

| Workflow | File | Runs on |
| --- | --- | --- |
| Check | `.github/workflows/check.yml` | pull requests, pushes to `main`, manual dispatch |
| Pages | `.github/workflows/pages.yml` | pull requests, pushes to `main`, manual dispatch, `decomp-updated` repository dispatch, weekly schedule |

## Check

Check compiles gameware against the `main` commits of mk-deception
(`GQNE5D`, `SLUS_208.81`) and mk-da (`GMKE5D`), compares every unit with
retail through `tools/compare_rw.py`, and fails through `tools/ci_gate.py`
when the change loses a match that its base commit had. The results appear in
the run's job summary.

## Pages

Pages builds the objdiff reports of the mk-deception and mk-da `main` commits,
then builds the DeDuck site from `deduck.json`.

Every run uploads the built site as the workflow artifact `deduck_site`, which
can be downloaded from the run's summary page or with
`gh run download <run-id> -R ShulkMaster/gameware -n deduck_site`. It is kept
for the repository's default artifact retention.

Runs on `main` also upload the site as the Pages artifact and deploy it to
GitHub Pages. Pull request runs do not deploy.

## Pull requests from forks

Both workflows need the private build image `ghcr.io/shulkmaster/mk-da-build`,
and Pages also needs the `@shulkmaster` npm registry. Neither is available to
pull requests from forks: Check skips its retail compare for them, and Pages
skips all of its jobs, so no site artifact is built for a fork pull request.
