# src

## Overview

Core implementation module (`src/libpcp_qwt/src`) for `libpcp_qwt`, providing PCP library routines (`qwt_plot_layout.h, qwt_plot_layout.cpp`).

## Interface

- `[qwt_plot_layout.cpp:LayoutData]` — data structure / class definition
- `[qwt_plot_layout.cpp:LegendData]` — data structure / class definition
- `[qwt_plot_layout.cpp:LabelData]` — data structure / class definition
- `[qwt_plot_layout.cpp:ScaleData]` — data structure / class definition
- `[qwt_plot_layout.cpp:CanvasData]` — data structure / class definition
- `[qwt_plot_layout.cpp:LayoutHintData]` — data structure / class definition
- `[qwt_plot_layout.cpp:LayoutEngine]` — data structure / class definition
- `[qwt_plot_layout.cpp:Dimensions]` — data structure / class definition
- `[qwt_plot_layout.cpp:QwtPlotLayout]` — data structure / class definition

## Invariants

- None

## Side Effects

- None

## Verification

- Run: `cd qa && ./check`
