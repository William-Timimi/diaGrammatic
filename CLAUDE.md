# Working in this repository

## Start here
**Before doing anything else, read [`claude-summary.md`](claude-summary.md).** It
is a broad, stable overview of the project — architecture, layout, the on-disk file
format, build/test commands, and core conventions — so you can get oriented
quickly. It is intentionally high-level; for current, detailed behavior read the
source itself: per-function docs in the headers (`src/**/*.h`), user-facing
features in `README.md`, and behavior contracts in `tests/test_main.cpp`.

## The header-documentation rule (important)
Header files (`src/**/*.h`) are the primary interface documentation. They MUST
stay commented thoroughly enough that another engineer — or model — can **call
any function correctly by reading only the header**, without opening the `.cpp`.

For every public/protected function, the header comment should cover:
- what it does and its role,
- the meaning of each parameter and the return value,
- side effects (signals emitted, scene/widget mutations, file I/O, repaints),
- any text / file FORMAT it produces or parses (give the exact shape).

When you change a function's behavior, update its header comment in the same
edit. Treat opening a `.cpp` to understand how to *use* a function as a sign the
header is under-documented — fix the header.

## Keep the docs and tests up to date
Treat these as part of "done" for every change — update them in the SAME change
that adds the feature or fix, never as a follow-up:

- **`claude-summary.md`** is a broad project overview, NOT a changelog. Update it
  ONLY for big/architectural changes — a new subsystem or major component, a change
  to the on-disk file format, new build/run/test commands, or a structural shift in
  how the app is wired. Do NOT touch it for routine features or bug fixes; those are
  captured by the headers, `README.md`, and the tests. Keep it brief and high-level
  — a map, not a manual.
- **`README.md`** must be kept in sync with the codebase whenever new features
  are added or existing behavior changes (features list, usage, file format,
  build/test instructions). It is the user-facing manual.
- **Tests** (`tests/test_main.cpp`) must be kept up to date: add tests for every
  new feature and every bug fix, and update existing tests when behavior changes.
  Assert on observable behavior (e.g. loaded-canvas state), not on file-format
  internals, so they survive format tweaks. A change is not done until the build
  succeeds AND the full suite passes.

Detailed per-function API docs live in the headers (see the rule above).

## Build & test
Run from the repository root (where the `Makefile` lives). Use the Makefile
targets — do not `cd`, do not use absolute paths, and do not chain tool
sub-commands; the Makefile already encapsulates the toolchain paths and steps:
- `make` — build the app and tests.
- `make test` — build and run the test suite.
- `make run` — build, bundle the Qt runtime, and launch the app.

On Windows the MinGW make is `mingw32-make` (same targets). Prefer these targets
over calling `cmake`, `ctest`, or `windeployqt` yourself. See `README.md` for
prerequisites and how to override the toolchain location.

**Always recompile and run the tests after implementing a feature or fix.** Run
`make test` (Windows: `mingw32-make test`) before considering any change done; it
recompiles and runs the full suite. A change is NOT complete until the build
succeeds AND every test passes — report the result. Add/update tests for the
change in the same commit (see the tests rule above).
