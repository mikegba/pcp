# include

## Overview

MinGW-w64 compatibility headers for Windows PDH, Event Tracing for Windows (ETW), and Windows Event Log APIs (`pdh.h, evntrace.h, winevt.h`).

## Interface

- `[_mingw_unicode.h:_INC_CRT_UNICODE_MACROS]` — macro / constant definition
- `[_mingw_unicode.h:__MINGW_NAME_AW]` — macro / constant definition
- `[_mingw_unicode.h:__MINGW_NAME_AW_EXT]` — macro / constant definition
- `[_mingw_unicode.h:__MINGW_NAME_UAW]` — macro / constant definition
- `[_mingw_unicode.h:__MINGW_NAME_UAW_EXT]` — macro / constant definition
- `[_mingw_unicode.h:__MINGW_STRING_AW]` — macro / constant definition
- `[_mingw_unicode.h:__MINGW_PROCNAMEEXT_AW]` — macro / constant definition
- `[evntcons.h:_EVENT_RECORD]` — data structure / class definition
- `[evntcons.h:EVENTSECURITYOPERATION]` — typedef structure/enum
- `[evntcons.h:DUMMYSTRUCTNAME]` — typedef structure/enum
- `[evntcons.h:__MINGW_EXTENSION]` — macro / constant definition
- `[evntcons.h:EVENT_HEADER_PROPERTY_XML]` — macro / constant definition
- `[evntcons.h:EVENT_HEADER_PROPERTY_FORWARDED_XML]` — macro / constant definition
- `[evntcons.h:EVENT_HEADER_PROPERTY_LEGACY_EVENTLOG]` — macro / constant definition
- `[evntcons.h:EVENT_HEADER_FLAG_EXTENDED_INFO]` — macro / constant definition
- `[evntcons.h:EVENT_HEADER_FLAG_PRIVATE_SESSION]` — macro / constant definition
- `[evntcons.h:EVENT_HEADER_FLAG_STRING_ONLY]` — macro / constant definition
- `[evntcons.h:EventAccessControl]` — public declaration
- `[evntcons.h:EventAccessQuery]` — public declaration
- `[evntcons.h:EventAccessRemove]` — public declaration

## Invariants

- None

## Side Effects

- `[winevt.h:system]` — spawns external child processes

## Verification

- Run: `cd qa && ./check`
