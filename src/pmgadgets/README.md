# pmgadgets

## Overview

Performance Co-Pilot daemon/client component (`pmgadgets`) implemented in `global.h, pmgadgets.h, tokens.h, main.cpp`.

## Interface

- `[global.h:AppData]` — data structure / class definition
- `[pmgadgets.h:PmGadgets]` — data structure / class definition
- `[tokens.h:TOK_LINE]` — macro / constant definition
- `[tokens.h:TOK_LABEL]` — macro / constant definition
- `[tokens.h:TOK_BAR]` — macro / constant definition
- `[tokens.h:TOK_MULTIBAR]` — macro / constant definition
- `[tokens.h:TOK_BARGRAPH]` — macro / constant definition
- `[tokens.h:TOK_LED]` — macro / constant definition
- `[tokens.h:TOK_LEGEND]` — macro / constant definition
- `[tokens.h:TOK_COLOURLIST]` — macro / constant definition
- `[tokens.h:TOK_ACTIONLIST]` — macro / constant definition
- `[tokens.h:TOK_BAD_RES_WORD]` — macro / constant definition
- `[tokens.h:TOK_UPDATE]` — macro / constant definition
- `[tokens.h:TOK_METRIC]` — macro / constant definition
- `[main.cpp:main]` — CLI entry point
- `[parse.cpp:MetricData]` — data structure / class definition
- `[parse.cpp:TokenList]` — typedef structure/enum
- `[parse.cpp:ActionListFlags]` — typedef structure/enum
- `[parse.cpp:AddMetrics]` — public function
- `[parse.cpp:ParseVersion]` — public function

## Invariants

- `[pmgadgets-args.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmgcisco.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmgcluster.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced
- `[pmgshping.sh:PCP_DIR]` — requires PCP environment configuration (`pcp.env`) to be sourced

## Side Effects

- `[pmgadgets-args.sh:pmprobe]` — invokes PCP daemon or utility binaries
- `[pmgadgets-args.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[pmgcisco.sh:pminfo]` — invokes PCP daemon or utility binaries
- `[pmgcisco.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[pmgcluster.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[pmgshping.sh:rm]` — creates, rotates, or removes filesystem logs/archives/configs
- `[pmgsys.py:pmContext]` — opens PMAPI context to fetch live or archive metrics

## Verification

- Run: `cd qa && ./check`
