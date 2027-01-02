# Crow CI

Checks for [Crow CI](https://ci.openrac.dev). The agent setup is the same as OpenRAC's (its
`.crow/README.md`). Each workflow runs `.crow/scripts/ci.sh <job>` on a Linux x86_64 agent
(docker or podman). `checks` and `build` run once per merge queue batch, not on every pull
request push; `progress` runs on pull requests too, merged into their target branch. Every decomp
repository (rac1-decomp to rac5-sm-decomp, rac-sac-decomp) uses the same workflows, scripts and
progress branch.

| Workflow | Runs on | What it does |
|---|---|---|
| `checks` | `queue/main`, by hand | The tests, the `--check` of the unit tables and of the data tables, no game data |
| `progress` | pull requests, `queue/main`, by hand | The committed progress reports are current and pass objdiff |
| `build` | `queue/main`, by hand | The game built from the agent's discs matches them, and so do the reports |
| `publish` | push to `main` | `progress`, then the reports go to the `progress` branch |

`queue/main` is the merge queue's branch ([merge-queue](https://git.openrac.dev/OpenRAC/merge-queue)).

The log shows one line per step and a short result. A long tool's output goes to
`.crow-out/<name>.log`; when it fails, its last 100 lines are shown. A failed job ends with the
command, the line, and the free disk and memory.

## Scripts

| File | What it is |
|---|---|
| `scripts/ci.sh` | The jobs. Only this file differs between the decomp repositories. |
| `scripts/lib.sh` | Log, cache, pixi, pull request merge, report checks and publish. The same everywhere. |
| `scripts/reports.py` | The reports' index (`reports.json`) and the progress summary. The same everywhere. |
| `scripts/discs.py` | Finds a disc image and checks its SHA-256. The same everywhere. |

## Tools

`checks`, `progress` and `publish` run in a plain Ubuntu container. Every tool comes from
[`pixi.toml`](../pixi.toml) at the versions [`pixi.lock`](../pixi.lock) pins: Python and git.
pixi itself and objdiff's command-line tool are downloaded at fixed versions and checked by
SHA-256. To change a version, edit `pixi.toml`, run `pixi lock` and commit both files.

`build` runs in the same plain Ubuntu container: the disc checks need only Python.

## Discs

`build` runs only on an agent labelled `discs-sac=yes` (in its `CROW_AGENT_LABELS`), and fails
when that agent has no good image, so a pass always means the discs were checked. `checks` and
`progress` never need a disc. To build, put the images on the agent, one name each, as in
OpenRAC's CI, and give it the label:

| File | Release |
|---|---|
| `rac6-ntsc.iso` | USA v1.00 (`SCUS_976.23`), the primary |
| `rac6-pal.iso` | Europe v1.00 (`SCES_554.96`) |

The job looks in `OPENRAC_DISCS` (folders, `:` between them), then in `discs` beside the cache
folder (`/ci-cache/discs` in containers). An image counts only when its SHA-256 is the one in
`scripts/ci.sh`; the hash is read once per copy. A release without a good image is not built,
and the log says why.

For each disc it dumps the programs (`tools/versions.py dump`) and checks them against the
committed tables (`tools/versions.py check`). It fails when `config/` or `progress/` then
differ from what is committed.

`build` does not compile `src/`: `tools/build.py` takes its toolchain as local binaries
(`config/toolchain.json`) that CI cannot fetch.

Nothing from a disc leaves the agent: the build stays in the workspace and nothing is uploaded
or cached. Pull request code runs on the agent and can read its disc folder, so keep Crow's
approval for fork pull requests on.

## Caches

pixi's environment, objdiff and the build's tools stay on the agent, in the folder OpenRAC uses:
`/ci-cache` in containers (the owner mounts a host folder there), `/var/cache/openrac-ci` or
`~/.cache/openrac-ci` on a local agent, in a `rac-sac-decomp` folder. Without one, each run starts
from nothing. Every download is checked again at each use.

## Progress branch

`publish` puts the reports on the `progress` branch, one commit per change, as Lombyte does.
ByteMatch reads them there. Only main's newest commit publishes. A pull request's log shows
its change against its target branch.

`reports.json` on that branch lists every version: its ByteMatch id, its objdiff report and, if
there is one, its functional C list. ByteMatch reads it the same way in every decomp repository.
`default` is the version ByteMatch shows first.

| Version | Report | Made by |
|---|---|---|
| `SCUS_976.23` | `report.json` | the default; `progress/report.json`, with `functional.json` |
| `SCES_554.96` | `pal/report.json` | `progress/pal/` |

The token is `FORGEJO_REPO_TOKEN`: the `openrac-ci` bot's Forgejo token, from the OpenRAC
organization secret `forgejo_repo_token` in Crow (events push, tag, cron, manual; never pull
requests), the same in every OpenRAC repository. The bot needs write access here. Only
`publish` names it, and the repository does not need to be trusted in Crow. The token reaches
git only for publish's fetches and push, never the tools the job runs, its command line or the
log. The repositories are visible only to signed-in users, so a pull request's
clone step, the only one signed in, merges it into its target branch.
