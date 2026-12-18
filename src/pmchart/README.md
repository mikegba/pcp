# pmchart

## Overview

Performance Co-Pilot daemon/client component (`pmchart`) implemented in `aboutdialog.h, chart.h, chartdialog.h, colorbutton.h`.

## Interface

- `[aboutdialog.h:AboutDialog]` — data structure / class definition
- `[chart.h:Chart]` — data structure / class definition
- `[chart.h:ChartPicker]` — data structure / class definition
- `[chart.h:ChartEngine]` — data structure / class definition
- `[chart.h:ChartCurve]` — data structure / class definition
- `[chart.h:ChartItem]` — data structure / class definition
- `[chart.h:TableWidgetItem]` — data structure / class definition
- `[chart.h:Style]` — typedef structure/enum
- `[chartdialog.h:ChartDialog]` — data structure / class definition
- `[colorbutton.h:ColorButton]` — data structure / class definition
- `[colorscheme.h:ColorScheme]` — data structure / class definition
- `[exportdialog.h:ExportDialog]` — data structure / class definition
- `[exportdialog.h:ExportFileDialog]` — data structure / class definition
- `[gadget.h:Gadget]` — data structure / class definition
- `[groupcontrol.h:GroupControl]` — data structure / class definition
- `[groupcontrol.h:State]` — typedef structure/enum
- `[hostdialog.h:HostDialog]` — data structure / class definition
- `[infodialog.h:InfoDialog]` — data structure / class definition
- `[main.h:Settings]` — typedef structure/enum
- `[main.h:TIMEAXISFUDGE]` — macro / constant definition

## Invariants

- `[main.cpp:pmGetOptions]` — CLI option validation invariant
- `[chart.cpp:Q_ASSERT]` — runtime assertion invariant
- `[chart.cpp:PM_ERR_CONV]` — PCP error boundary check
- `[chartdialog.cpp:PM_ERR_CONV]` — PCP error boundary check
- `[metricdetails.cpp:Q_ASSERT]` — runtime assertion invariant
- `[openviewdialog.cpp:Q_ASSERT]` — runtime assertion invariant
- `[sampling.cpp:Q_ASSERT]` — runtime assertion invariant
- `[tracing.cpp:Q_ASSERT]` — runtime assertion invariant
- `[view.cpp:PM_ERR_CONV]` — PCP error boundary check

## Side Effects

- `[timecontrol.h:socket]` — performs network / IPC socket I/O
- `[main.cpp:connect]` — performs network / IPC socket I/O
- `[pmchart.cpp:connect]` — performs network / IPC socket I/O
- `[pmchart.cpp:open]` — performs local filesystem or procfs/sysfs I/O
- `[aboutdialog.cpp:connect]` — performs network / IPC socket I/O
- `[chart.cpp:connect]` — performs network / IPC socket I/O
- `[chart.cpp:system]` — spawns external child processes
- `[chartdialog.cpp:connect]` — performs network / IPC socket I/O
- `[exportdialog.cpp:connect]` — performs network / IPC socket I/O
- `[exportdialog.cpp:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`
