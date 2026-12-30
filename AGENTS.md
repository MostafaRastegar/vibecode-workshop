# AGENTS.md

## What this repo is
- Persian-language workshop kit (4 hours, 2 sections incl. 20-min break): "Vibecoding" (prompting -> engineering orchestration) using OpenCode + FastAPI + pytest.
- Content repo only: Markdown + a copyable starter template. No app build, no test suite, no CI.

## Source-of-truth map
- `workshop/02-runbook.md` — **canonical instructor script** (timing, teaching flow, prompts, wait blocks, Plan B). Edit this first when the session flow changes.
- `workshop/03-demo-guide.md` — operational demo/how-to; must match runbook flow and commands.
- `workshop/04-participant-pack.md` — handout; keeps its own copy of core participant prompts (A/B/C/D) and checklists. Keep in sync with runbook intent.
- `README.md` — repo entry point; keep file map/timing/quick-start accurate.
- `workshop/01-landing.md` — promo copy (standalone).
- `workshop/starter/` — **deliverable template copied by participants**. Treat as product content, not repo-meta.
- `workshop/archive/old_original/` — archived raw material; non-canonical, do not update to "fix" drift.

## Non-obvious constraints
- `workshop/starter/AGENTS.md` is the workshop protocol given to participants (and read by the starter agents). It is intentionally different from this root `AGENTS.md`. Do not merge/replace one with the other.
- Keep `workshop/starter/AGENTS.md` at the **starter root** (not under `.opencode/agents/`); runbook/demo-guide/agents reference it there.
- Prompt IDs are part of the runbook contract: `D1, P1, P1b, P2, P3-secret, P3-loop, P4, P5`. Runbook contains full prompt text at the point of use plus an index; preserve IDs/order when editing.
- Session timing must total **240 min** (Section 1 = 110, break = 20, Section 2 = 110). If you change block durations, update the section tables and the totals.
- Agent runs in the script are budgeted at **~5 min**; keep an explicit "while waiting" teaching action after each prompt-send step.
- Domain is fixed to the **Blog Post API** (in-memory, no DB/auth): `GET/POST/GET{id}/DELETE{id}`. Keep examples/prompts consistent with this domain.
- Docs are Persian with English technical terms; keep that style.

## Verification (manual)
- No automated checks. After edits, sanity-check consistency:
  - `rg -n "P1b|P3-loop|/path/to/workshop/starter|blog-demo-agents" workshop README.md` (stale paths/names)
  - Confirm prompt names/order match across runbook, demo-guide, participant-pack.
  - Confirm timing arithmetic in `workshop/02-runbook.md` still sums to 240 min.