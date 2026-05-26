# AGENTS.md

## Verified Project Shape
- Main implementations are:
  - `src/main.cpp`: console app to solve `Ax = b` using LU factorization with partial pivoting.
  - `src/descompocicon.cpp`: console app that performs LU decomposition following the provided pseudocode (no pivoting) and prints `L` and `U`.
  - `src/substitute.cpp`: console app that applies the provided `Substitute(a,n,b,x)` pseudocode over a compact LU matrix and prints `x`.
  - `src/ludecomp.cpp`: console app that implements full `Ludecomp(a,b,n,tol,x,er)` with scaled partial pivoting (`o`, `s`) and subsequent substitution.
  - `src/prototipo-1.cpp`: educational console app with predefined systems that shows LU solving steps from equations -> matrix -> decomposition -> substitution.
  - `src/prototipo-2.cpp`: educational console app where the user inputs equations and it shows the full LU solving walkthrough.
  - `src/prototipo-3.cpp`: educational console app equivalent to prototipo-2 but with a simpler interface and more organized output from decomposition onward.
  - `src/prototipo-4.cpp`: educational console app equivalent to prototipo-3 that asks whether to solve another system at the end of each run.
  - `prototipo-web.html`: standalone HTML page (open with double-click) that replicates prototipo-4's functionality with a modern card-based UI.
- Build automation is only the root `makefile`; there is no other build/test/lint/typecheck config.
- There is no CI config (`.github/workflows/` absent) and no language package manifests.
- `test_verificacion.ps1`: PowerShell script that runs the solver with 4 known systems (3x3 through 6x6) and reports pass/fail with clean formatted output.

## Developer Commands (Exact)
- Build all binaries: `make`
- Run solver (`Ax=b`): `make run`
- Run decomposition viewer: `make run_descompocicon`
- Run substitute pseudocode: `make run_substitute`
- Run full Ludecomp pseudocode: `make run_ludecomp`
- Run educational prototype: `make run_prototipo1`
- Run interactive educational prototype: `make run_prototipo2`
- Run organized interactive educational prototype: `make run_prototipo3`
- Run organized interactive prototype with repeat option: `make run_prototipo4`
- Run web page: `make run_web`
- Clean binaries: `make clean`

## Command Order
- For normal verification: `make` -> `make run`.
- For decomposition flow verification: `make` -> `make run_descompocicon`.
- For substitution flow verification: `make` -> `make run_substitute`.
- For full Ludecomp verification: `make` -> `make run_ludecomp`.
- For educational walkthrough verification: `make` -> `make run_prototipo1`.
- For interactive educational walkthrough verification: `make` -> `make run_prototipo2`.
- For organized interactive educational walkthrough verification: `make` -> `make run_prototipo3`.
- For organized interactive walkthrough with repeat verification: `make` -> `make run_prototipo4`.

## Output/Artifacts
- Compiled binary paths:
  - `bin/lu_solver.exe`
  - `bin/descompocicon.exe`
  - `bin/substitute.exe`
  - `bin/ludecomp.exe`
  - `bin/prototipo-1.exe`
  - `bin/prototipo-2.exe`
  - `bin/prototipo-3.exe`
  - `bin/prototipo-4.exe`
  - `prototipo-web.html`

## Agent Guardrails
- Do not invent extra entrypoints beyond `src/main.cpp`, `src/descompocicon.cpp`, `src/substitute.cpp`, `src/ludecomp.cpp`, `src/prototipo-1.cpp`, `src/prototipo-2.cpp`, `src/prototipo-3.cpp`, `src/prototipo-4.cpp`, and `prototipo-web.html`.
- If you add tests/tooling/commands, update this file with exact commands and required order.
