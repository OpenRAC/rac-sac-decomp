# Docs

Every doc of this repository. New here? Read [state.md](state.md), then [building.md](setup/building.md) and
[method.md](contributing/method.md).

| Doc | What it covers |
|---|---|
| [state.md](state.md) | Anchor file: current measured state, verified metrics and next steps |
| [setup/building.md](setup/building.md) | Setup, your discs and the checks |
| [setup/versions.md](setup/versions.md) | Supported releases (USA and Europe), program tables and cross-version checks |
| [contributing/method.md](contributing/method.md) | The wave protocol, from the foundation lot to pull request integration |
| [contributing/evidence.md](contributing/evidence.md) | What counts as matching proof, and what does not |
| [contributing/gates.md](contributing/gates.md) | The four gates: body gate, placement gate, module gate and complete-program gate |
| [contributing/data-in-c.md](contributing/data-in-c.md) | The initialised data in C: the definitions, the values from your own disc and the byte comparison |
| [inferred-forms.md](inferred-forms.md) | Every function whose source uses a form that the retail code shows only through a trace |
| [system-blocks.md](system-blocks.md) | The library routines whose source keeps a statement of ordinary instructions, with the evidence |
| [contributing/reuse.md](contributing/reuse.md) | Method and toolchain reuse from sibling OpenRAC projects (RAC1, RAC2, RAC5) |
| [agents/prompt.md](agents/prompt.md) | Starter prompt: project identity, workstation setup and agent mandate |

## Where things are

| Path | Description |
|---|---|
| `src/` | Accepted authored C/C++ definitions, one per function (`.c`, or `.cc` for C++) |
| `src/levels/shared/` | Level functions found in several modules: one source each, linked at every placement |
| `src/levels/<NN_name>/` | Level functions of one module only (`frontend/`, `01_museum/` ... `32_credits/`) |
| `src/boot/` | Functions of the boot executable, one file per address (`func_<address>.c`) |
| `src/pal/` | The functions of the European release whose code differs, with the path of their USA source ([versions](setup/versions.md#the-european-release)) |
| `src/data/` | The initialised data, one definition per object and no value ([data in C](contributing/data-in-c.md)) |
| `include/data/` | The records of the initialised data |
| `nonmatching/` | Useful but nonmatching attempts, indexed by function |
| `config/` | Pinned metadata: target identities, toolchain profile, placement tables |
| `config/versions/` | Multi-version configurations (`us/`, `pal/`): `programs.tsv`, `modules.tsv`, `target.json`, and the places, sources and units of the European release |
| `config/levels/` | Level module catalogues, code intervals, baseline, placement tables and the function units (`units.tsv`) |
| `config/boot/` | Boot executable inventory, slot surveys, placement tables and the function units (`units.tsv`) |
| `config/data_in_c.tsv`, `config/*/data_blocks.tsv` | The catalogue of the initialised data and its placements |
| `config/units_summary.json` | The counted totals of `tools/function_units.py`, behind the progress report |
| `tools/` | Reusable tools (versions, rel, elf, disc, inspection, baseline, gates) with tests |
| `tests/` | Unit tests for repository tools (synthetic test data only) |
| `docs/` | Method, gates, evidence standards, reuse, and version documentation |
| `work/` | Private workspace: modules, bounds, lots, agent dossiers (git-ignored except templates) |
