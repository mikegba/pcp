# pmview

## Overview

Performance Co-Pilot daemon/client component (`pmview`) implemented in `barmod.h, barobj.h, baseobj.h, colorlist.h`.

## Interface

- `[barmod.h:BarBlock]` — data structure / class definition
- `[barmod.h:BarMod]` — data structure / class definition
- `[barobj.h:BarObj]` — data structure / class definition
- `[baseobj.h:BaseObj]` — data structure / class definition
- `[colorlist.h:ColorList]` — data structure / class definition
- `[colorlist.h:ColorSpec]` — data structure / class definition
- `[colormod.h:ColorMod]` — data structure / class definition
- `[colorscale.h:ColorStep]` — data structure / class definition
- `[colorscale.h:ColorScale]` — data structure / class definition
- `[colorscalemod.h:ColorScaleMod]` — data structure / class definition
- `[defaultobj.h:DefaultObj]` — data structure / class definition
- `[gridobj.h:GridItem]` — data structure / class definition
- `[gridobj.h:GridObj]` — data structure / class definition
- `[labelobj.h:LabelObj]` — data structure / class definition
- `[launch.h:Launch]` — data structure / class definition
- `[link.h:Link]` — data structure / class definition
- `[main.h:Settings]` — typedef structure/enum
- `[main.h:_POS_]` — macro / constant definition
- `[main.h:void]` — public declaration
- `[main.h:readSettings]` — public declaration

## Invariants

- `[colorlist.cpp:assert]` — runtime assertion invariant
- `[gridobj.cpp:assert]` — runtime assertion invariant
- `[modlist.cpp:assert]` — runtime assertion invariant

## Side Effects

- `[main.cpp:connect]` — performs network / IPC socket I/O
- `[main.cpp:fopen]` — performs local filesystem or procfs/sysfs I/O
- `[pmview.cpp:connect]` — performs network / IPC socket I/O
- `[pmview.cpp:open]` — performs local filesystem or procfs/sysfs I/O
- `[error.cpp:execution]` — spawns external child processes
- `[launch.cpp:write]` — performs local filesystem or procfs/sysfs I/O
- `[scenegroup.cpp:open]` — performs local filesystem or procfs/sysfs I/O

## Verification

- Run: `cd qa && ./check`
