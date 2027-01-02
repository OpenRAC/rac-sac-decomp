#!/usr/bin/env bash
# The jobs of Crow CI (.crow/*.yaml), one per workflow:
#
#   .crow/scripts/ci.sh checks     tests and the tables' checks, no game data
#   .crow/scripts/ci.sh progress   the committed progress reports are current and valid
#   .crow/scripts/ci.sh publish    progress, then the reports go to the progress branch
#   .crow/scripts/ci.sh build      the agent's discs against the committed tables (none: it fails)
#
# A pull request is checked as it will land: merged into its target. Every job takes its tools
# from pixi (lib.sh).
set -euo pipefail

job=${1:?usage: ci.sh checks|progress|publish|build}

# --- this repository ---

ci_name=rac-sac-decomp
base_branch=main

# shellcheck source=.crow/scripts/lib.sh
. "$(dirname "${BASH_SOURCE[0]}")/lib.sh"

# The versions (tools/versions.py). us is the primary.
versions=(us pal)
# Each version's disc image on the agent and its SHA-256 (tools/versions.py).
declare -A discs=(
    [us]="rac6-ntsc.iso 128abfa2fb8eb4dc253513d3beb9029dfb8698966ecc7b8266230e8739b8e908"
    [pal]="rac6-pal.iso c7ee9dbf93fc0f09db612167598ba8052494bf0f2ab7528241973b4625dca817"
)

# --- checks ---

job_checks() {
    say "No game data or build output"
    python3 tools/check_repository.py
    say "Tests"
    python3 -m unittest discover -b -q -s tests
    say "Unit tables: one definition per function, counted once"
    python3 tools/function_units.py --check
    say "Initialised data: placements, declarations and measurements"
    python3 tools/data_places.py --check
    python3 tools/data_in_c.py check
}

# --- progress ---

# The reports as the progress branch holds them: progress/'s layout.
stage_reports() {
    rm -rf "$reports"
    mkdir -p "$reports/pal"
    cp progress/report.json progress/functional.json "$reports/"
    cp progress/pal/report.json "$reports/pal/"
    python3 .crow/scripts/reports.py index "$reports" SCUS_976.23 \
        SCUS_976.23=report.json,functional.json SCES_554.96=pal/report.json
}

# The committed reports (progress/, tools/gen_progress_report.py). No disc is needed.
job_progress() {
    say "The committed reports are current"
    quiet progress python3 tools/gen_progress_report.py --check
    echo "current"
    stage_reports
    check_reports
}

# --- build ---

# Each disc the agent has: its programs dumped and checked against the committed tables. The
# source build (tools/build.py) does not run here: its toolchain is local binaries
# (config/toolchain.json) that CI cannot fetch. Nothing from a disc leaves the agent.
job_build() {
    local version image found=0
    for version in "${versions[@]}"; do
        # shellcheck disable=SC2086 # the table's two words
        if ! image=$(find_disc ${discs[$version]} 2> "$out/disc.txt"); then
            say "$version: no disc"
            cat "$out/disc.txt"
            continue
        fi
        say "$version: $image"
        quiet "dump-$version" python3 tools/versions.py dump --version "$version" --image "$image"
        python3 tools/versions.py check --version "$version" --image "$image"
        found=$((found + 1))
    done
    if [ "$found" = 0 ]; then
        echo "no disc on this agent: nothing was checked (.crow/README.md, Discs)" >&2
        exit 1
    fi
    say "The tables equal the committed ones"
    if ! git diff --quiet -- config progress; then
        git diff --stat -- config progress >&2
        echo "these differ from what is committed (docs/setup/versions.md)" >&2
        exit 1
    fi
    echo "equal; the source build is not run in CI (.crow/README.md, Discs)"
}

# --- the job ---

case $job in
    publish)
        [ -n "$forgejo_repo_token" ] || { echo "publish needs the forgejo_repo_token secret (.crow/README.md)" >&2; exit 1; }
        setup_pixi
        ;;
    checks | progress | build) setup_pixi ;;
    *)
        echo "unknown job: $job" >&2
        exit 2
        ;;
esac
merge_target
"job_$job"
