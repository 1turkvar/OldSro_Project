"""No production output is generated. Run with VC8 env.cmd from the repository."""
from pathlib import Path
import contextlib
import io
import os
import subprocess
import sys
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import gen_ninja as ninja
import check_memory_safety as check


class Profiles(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        os.chdir(ROOT)
        cls.normal = check.profile("1")
        cls.strict = check.profile("strict")

    def test_production(self):
        for macros, out in (([], "build"), ([("FAST", "1")], r"build\fast")):
            graph, _ = ninja.describe(macros)
            self.assertEqual(graph.out, out)
            self.assertFalse(graph.safety)
            self.assertEqual(len(graph.compiles), len(self.normal.compiles))
            for source, obj, cmd in graph.compiles:
                self.assertIn("/O2", cmd.split())
                self.assertNotIn("/RTC1", cmd)
                self.assertNotIn("SRO_MEMORY_CHECKS", cmd)
                self.assertEqual("/GL" in cmd.split(), not macros and source != r"tools\dxguid_vc8.c")

    def test_invalid_modes(self):
        for extra in (["FAST=1"], ["OUT=build"], ["OUT=build\\fast"], ["SAFETY=0"]):
            with self.assertRaises(SystemExit):
                ninja.build(["SAFETY=1"] + extra + ["gateway"])

    def test_no_publish(self):
        for mode in ("1", "strict"):
            with patch.object(ninja, "generate"), patch.object(ninja, "sync_binout") as sync, \
                    patch.object(subprocess, "call", return_value=0):
                self.assertEqual(ninja.build(["SAFETY=" + mode, "gateway"]), 0)
                sync.assert_not_called()

    def test_project_filter_and_variants(self):
        for invalid in ("tools/dxguid_vc8.c", "ThirdParty/a.cpp", "absent.cpp"):
            with self.assertRaises(RuntimeError):
                check.selected_units(self.normal, [invalid], False)
        path = "Common/Framework/ClientNetBase.cpp"
        units = check.selected_units(self.normal, [path], False)
        self.assertGreater(len(units), 1)
        self.assertEqual(len(units), len(set(unit[1] for unit in units)))
        flags = check.arguments(units[0][2])
        self.assertIn("-std=c++98", flags)
        self.assertIn("-fms-compatibility-version=14.00", flags)

    def test_missing_tools_and_timeout(self):
        for extra in (["--tidy", "missing-tidy-test-12345.exe"], ["--require-cppcheck"]):
            with patch.object(sys, "argv", ["check"] + extra), \
                    patch.object(check, "owner_tests"), patch.object(check.shutil, "which", return_value=None), \
                    patch.object(Path, "write_text"), contextlib.redirect_stdout(io.StringIO()), \
                    contextlib.redirect_stderr(io.StringIO()):
                self.assertEqual(check.main(), 1)
        with self.assertRaises(subprocess.TimeoutExpired):
            check.invoke([sys.executable, "-c", "import time;time.sleep(2)"], ROOT, 0.1)


if __name__ == "__main__":
    unittest.main(verbosity=2)
