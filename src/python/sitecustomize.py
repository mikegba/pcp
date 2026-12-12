"""PCP Windows DLL directory registration hook for Python 3.8+."""
import sys

if sys.platform == "win32":
    try:
        import pcp  # pylint: disable=unused-import
    except Exception:
        pass
