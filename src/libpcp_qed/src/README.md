# src

## Overview

Core implementation module (`src/libpcp_qed/src`) for `libpcp_qed`, providing PCP library routines (`qed.h, qed_actionlist.h, qed_app.h, qed_bar.h`).

## Interface

- `[qed_actionlist.h:QedActionList]` — data structure / class definition
- `[qed_app.h:QedApp]` — data structure / class definition
- `[qed_app.h:DebugOptions]` — typedef structure/enum
- `[qed_bar.h:QedBar]` — data structure / class definition
- `[qed_bar.h:QedMultiBar]` — data structure / class definition
- `[qed_bar.h:QedBarGraph]` — data structure / class definition
- `[qed_colorlist.h:QedColorList]` — data structure / class definition
- `[qed_colorpicker.h:QedColorPicker]` — data structure / class definition
- `[qed_colorpicker.h:QedColorLuminancePicker]` — data structure / class definition
- `[qed_colorpicker.h:QedColSpinBox]` — data structure / class definition
- `[qed_colorpicker.h:QedColLineEdit]` — data structure / class definition
- `[qed_colorpicker.h:QedColorShowLabel]` — data structure / class definition
- `[qed_colorpicker.h:rgb2hsv]` — public declaration
- `[qed_console.h:QedConsole]` — data structure / class definition
- `[qed_fileiconprovider.h:QedFileIconProvider]` — data structure / class definition
- `[qed_fileiconprovider.h:FileIconType]` — typedef structure/enum
- `[qed_gadget.h:QedGadget]` — data structure / class definition
- `[qed_groupcontrol.h:QedGroupControl]` — data structure / class definition
- `[qed_groupcontrol.h:QedTimeState]` — typedef structure/enum
- `[qed_label.h:QedLabel]` — data structure / class definition

## Invariants

- `[qed_app.cpp:pmGetOptions]` — CLI option validation invariant

## Side Effects

- `[qed_timecontrol.h:socket]` — performs network / IPC socket I/O
- `[qed_colorpicker.cpp:connect]` — performs network / IPC socket I/O
- `[qed_fileiconprovider.cpp:open]` — performs local filesystem or procfs/sysfs I/O
- `[qed_recorddialog.cpp:connect]` — performs network / IPC socket I/O
- `[qed_recorddialog.cpp:open]` — performs local filesystem or procfs/sysfs I/O
- `[qed_timecontrol.cpp:connect]` — performs network / IPC socket I/O
- `[qed_timecontrol.cpp:write]` — performs local filesystem or procfs/sysfs I/O
- `[qed_viewcontrol.cpp:write]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`
