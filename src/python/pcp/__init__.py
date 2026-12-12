"""Performance Co-Pilot Python package initialization."""
import os
import sys
import ctypes.util

_DLL_DIR_HANDLES = []

if sys.platform == "win32":
    _search_dirs = []
    _pcp_dir = os.environ.get("PCP_DIR", "")
    if _pcp_dir:
        _search_dirs.extend([
            os.path.join(_pcp_dir, "bin"),
            os.path.join(_pcp_dir, "lib"),
        ])
    _search_dirs.append(os.path.join(sys.base_prefix, "bin"))
    for _p in os.environ.get("PATH", "").split(os.pathsep):
        if _p:
            _search_dirs.append(_p)

    _seen_dirs = set()
    for _d in _search_dirs:
        try:
            _abs = os.path.abspath(_d)
        except Exception:
            continue
        _key = _abs.lower()
        if _key not in _seen_dirs and os.path.isdir(_abs):
            _seen_dirs.add(_key)
            if hasattr(os, "add_dll_directory"):
                try:
                    _DLL_DIR_HANDLES.append(os.add_dll_directory(_abs))
                except OSError:
                    pass

    _orig_find_library = ctypes.util.find_library

    def _pcp_win32_find_library(name):
        if name == "c":
            return _orig_find_library("msvcrt") or "msvcrt.dll"
        candidates = [f"{name}.dll", f"lib{name}.dll"] if not name.startswith("lib") else [f"{name}.dll"]
        for d in _search_dirs:
            if not d:
                continue
            for cand in candidates:
                full = os.path.join(d, cand)
                if os.path.isfile(full):
                    return full
        res = _orig_find_library(name)
        if res and res.lower().endswith(".dll"):
            return res
        if not name.startswith("lib"):
            res = _orig_find_library("lib" + name)
            if res and res.lower().endswith(".dll"):
                return res
        return None

    ctypes.util.find_library = _pcp_win32_find_library
