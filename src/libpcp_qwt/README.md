# libpcp_qwt

## Overview

Intermediate blueprint grouping `src/libpcp_qwt` subdirectories (src) within Performance Co-Pilot.

## Subdirectories & Boundaries

- `src`: [`./src/README.md`](./src/README.md) - Core implementation module (`src/libpcp_qwt/src`) for `libpcp_qwt`, providing PCP library routines (`qwt_plot_layout.h, qwt_plot_layout.cpp`).

## Interface

- From `./src/`: `[qwt_plot_layout.cpp:LayoutData]` — data structure / class definition
- From `./src/`: `[qwt_plot_layout.cpp:LegendData]` — data structure / class definition
- From `./src/`: `[qwt_plot_layout.cpp:LabelData]` — data structure / class definition

## Invariants

- None

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`
