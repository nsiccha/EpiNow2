"""Check regeneration orchestration without compiling or fitting a model.

Julia and the exporter are test doubles; wrapper and bridge generation run
normally. Numerical and compiler acceptance belongs to the package checks.
"""
import copy
import json
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest
from unittest.mock import patch

import regenerate


class RegenerationTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.here = self.root / "inst/dev/rk/package"
        self.here.mkdir(parents=True)
        original = Path(regenerate.__file__).parent
        for name in ("regenerate.py", "emit.jl", "make_wrapper.py",
                     "make_bridge.py", "readers.c.in", "tool_inventory.py",
                     "NOTICE"):
            shutil.copyfile(original / name, self.here / name)
        rmath = self.here.parent / "evidence/observation-params/rmath-bridge.c"
        rmath.parent.mkdir(parents=True)
        rmath.write_text("/* retained Rmath bridge */\n")
        self.installed = self.root / "src/rk_kernel.c"
        self.installed.parent.mkdir()
        self.installed.write_text("accepted package source\n")
        self.exporter = self.root / "rk/benchmark/cpp_export/export.py"
        self.exporter.parent.mkdir(parents=True)
        self.exporter.write_text("# shared exporter test double\n")
        self.identity = {
            "path": "benchmark/cpp_export/export.py", "commit": "rk-commit",
            "version": "0.1.493", "sha256": regenerate.sha(self.exporter),
        }
        self.inventory = self.root / "inventory.toml"
        self.inventory.write_text(
            'commit = "rk-commit"\n[packages.ReactiveKernels]\n'
            'version = "0.1.493"\n[packages.ReactiveKernels.files]\n'
            f'"{self.identity["path"]}" = "{self.identity["sha256"]}"\n')
        self.env = self.root / "env"
        self.env.mkdir()
        for name in ("Project.toml", "Manifest.toml"):
            (self.env / name).write_text("# fixture environment\n")
        self.plugin = self.root / "enzyme.so"
        self.plugin.write_bytes(b"plugin")
        self.cbe = self.root / "llvm-cbe"
        self.cbe.write_bytes(b"C backend")
        self.commands = []
        self.compiler_run = subprocess.run

    def run_command(self, command, **kwargs):
        self.commands.append(command)
        if command[-1] == "--version":
            return subprocess.CompletedProcess(command, 0)
        if command[0] == "julia":
            emitted = Path(command[5])
            emitted.mkdir()
            (emitted / "schema.json").write_text(json.dumps({
                "inputs": [["q", "Vector{Float64}"], ["n_time", "Int64"]],
                "basis_have": ["n_time"], "normaliser_have": ["n_time"],
                "trajectories": ["R"],
            }))
            (emitted / "emission.txt").write_text("fixture emission\n")
            descriptor = {"source": str(self.exporter), **self.identity}
            (emitted / "exporter.toml").write_text("".join(
                f"{key} = {json.dumps(value)}\n"
                for key, value in descriptor.items()))
            return subprocess.CompletedProcess(command, 0)
        if command[1] == str(self.exporter):
            output = Path(command[3])
            output.mkdir()
            (output / "kernel.c").write_bytes(
                b"/* RK_CPP_THIRD_PARTY_NOTICE fixture licence */\n"
                b"int fixture(void) { return 0; }\n")
            (output / "translation-unit.ii").write_text("fixture input\n")
            manifest = {
                "input": command[2],
                "input_sha256": regenerate.sha(command[2]),
                "enzyme_plugin_sha256": regenerate.sha(self.plugin),
                "versions": {"clang": "clang", "opt": "opt", "cbe": "cbe"},
                "tool_binaries": {
                    name: {"path": f"/tools/{name}", "sha256": digest}
                    for name, digest in (
                        ("clang", "clang-hash"), ("opt", "opt-hash"),
                        ("cbe", regenerate.sha(self.cbe)))
                },
                "artifacts": {p.name: regenerate.sha(p)
                              for p in output.iterdir()},
            }
            (output / "manifest.json").write_text(json.dumps(manifest))
            return subprocess.CompletedProcess(command, 0)
        return self.compiler_run(command, **kwargs)

    def generate(self, name, *options):
        output = self.root / name
        args = ["regenerate.py", "model-commit", str(output),
                "--env", str(self.env), "--tool-inventory", str(self.inventory),
                "--enzyme", str(self.plugin),
                "--enzyme-sha256", regenerate.sha(self.plugin),
                "--cbe", str(self.cbe),
                "--cbe-sha256", regenerate.sha(self.cbe), *map(str, options)]
        with patch.object(regenerate, "__file__", str(self.here / args[0])), \
                patch("sys.argv", args), \
                patch.object(subprocess, "run", side_effect=self.run_command), \
                patch.object(subprocess, "check_output",
                             side_effect=["model-commit\n", b"fixture model"]):
            regenerate.main()
        return output

    def test_staged_generation_uses_the_shared_exporter(self):
        output = self.generate("stage", "--stage-only")
        calls = [c for c in self.commands if str(self.exporter) in c]
        self.assertEqual(len(calls), 1)
        self.assertEqual(calls[0][-2:], ["--cbe", str(self.cbe)])
        self.assertEqual([c for c in self.commands if c[0] == str(self.cbe)],
                         [[str(self.cbe), "--version"]])
        self.assertEqual((output / "generated/rk_kernel.c").read_bytes(),
                         (output / "export/kernel.c").read_bytes())
        provenance = regenerate.read_provenance(output / "provenance.json")
        self.assertEqual(provenance["shared_exporter"], self.identity)
        repeated = self.generate(
            "repeat", "--verify-against", output / "provenance.json")
        receipt = json.loads((repeated / "reproduction.json").read_text())
        self.assertEqual(receipt["status"], "PASS")
        self.assertEqual(
            self.installed.read_text(), "accepted package source\n")

    def test_cuts_take_the_prepared_inputs(self):
        """No cut rebuilds data-only work on each call."""
        output = self.generate("layout", "--stage-only")
        wrapper = (output / "emit/enzyme-wrapper.cpp").read_text()
        abi = (output / "generated/rk_model_abi.h").read_text()
        exports = (output / "generated/rk_exports.cpp").read_text()
        self.assertNotIn("gp_full", wrapper + abi + exports)
        self.assertIn(
            "uint32_t epinow2_R(void *q, uint64_t q_n, uint64_t n_time, "
            "void *basis, uint64_t basis_n, void *result, uint64_t capacity, "
            "void *length);", abi)
        self.assertIn(
            "uint32_t gp_staged(void *q, uint64_t q_n, uint64_t n_time, "
            "void *basis, uint64_t basis_n, double count_log_normaliser, "
            "void *result);", abi)
        self.assertIn(
            "uint32_t count_log_normaliser(uint64_t n_time, void *result);",
            abi)
        self.assertIn('#include "count_log_normaliser.cpp"', wrapper)
        self.assertIn("SEXP epinow2_rk_prepare(SEXP data)", exports)
        self.assertIn(
            "SEXP epinow2_rk_evaluate(SEXP q, SEXP data, SEXP prepared)",
            exports)
        self.assertIn(
            "SEXP epinow2_rk_trajectories(SEXP q, SEXP data, SEXP prepared)",
            exports)

    def test_exporter_changes_are_refused_before_export(self):
        self.exporter.write_text("# changed source\n")
        with self.assertRaisesRegex(RuntimeError, "exporter differs"):
            self.generate("changed", "--stage-only")
        self.assertFalse(any(str(self.exporter) in c for c in self.commands))
        self.assertEqual(
            self.installed.read_text(), "accepted package source\n")

    def test_verification_checks_identity_but_allows_relocated_tools(self):
        output = self.generate("stage", "--stage-only")
        original = regenerate.read_provenance(output / "provenance.json")
        relocated = copy.deepcopy(original)
        relocated["export"]["input"] = "/another/build/wrapper.cpp"
        for tool in relocated["export"]["tool_binaries"].values():
            tool["path"] = "/another/tool"
        regenerate.verify_provenance(relocated, original)
        changes = (
            ("shared_exporter", "sha256"),
            ("export", "tool_binaries", "cbe", "sha256"),
            ("export", "enzyme_plugin_sha256"),
            ("export", "artifacts", "kernel.c"),
            ("generated", "rk_kernel.c"),
        )
        for keys in changes:
            with self.subTest(field=keys):
                changed = copy.deepcopy(original)
                target = changed
                for key in keys[:-1]:
                    target = target[key]
                target[keys[-1]] = "changed"
                with self.assertRaises(RuntimeError):
                    regenerate.verify_provenance(changed, original)

    def test_historical_verification_is_refused_before_tools_start(self):
        historical = self.root / "historical.json"
        historical.write_text('{"static_enzyme": {}}')
        with self.assertRaisesRegex(RuntimeError, "historical provenance"):
            self.generate("historical", "--verify-against", historical)
        self.assertEqual(self.commands, [])
        self.assertFalse((self.root / "historical").exists())

    def test_export_failure_preserves_package_and_allows_a_fresh_run(self):
        successful_run = self.run_command

        def fail_export(command, **kwargs):
            if command[1] == str(self.exporter):
                raise subprocess.CalledProcessError(1, command)
            return successful_run(command, **kwargs)

        with patch.object(self, "run_command", side_effect=fail_export):
            with self.assertRaises(subprocess.CalledProcessError):
                self.generate("failed", "--stage-only")
        self.assertEqual(
            self.installed.read_text(), "accepted package source\n")
        recovered = self.generate("recovered", "--stage-only")
        self.assertTrue((recovered / "provenance.json").is_file())

    def test_include_directories_reach_the_exporter_and_provenance(self):
        package = self.root / "library/BH"
        version = package / "include/boost/version.hpp"
        version.parent.mkdir(parents=True)
        (package / "DESCRIPTION").write_text(
            "Package: BH\nVersion: 1.90.0.1\nTitle: Boost C++ Header Files\n")
        version.write_text('#define BOOST_LIB_VERSION "1_90"\n')
        include = package / "include"
        output = self.generate("boost", "--stage-only", "--isystem", include)
        call = next(c for c in self.commands if str(self.exporter) in c)
        self.assertEqual(call[-2:], ["--isystem", str(include)])
        provenance = regenerate.read_provenance(output / "provenance.json")
        self.assertEqual(provenance["include_directories"], [{
            "boost_lib_version": "1_90",
            "r_package": {"name": "BH", "version": "1.90.0.1"},
        }])
        version.write_text('#define BOOST_LIB_VERSION "1_91"\n')
        with self.assertRaisesRegex(RuntimeError, "include_directories"):
            self.generate("changed-boost", "--verify-against",
                          output / "provenance.json", "--isystem", include)

    def test_changed_export_artifact_is_refused_before_assembly(self):
        successful_run = self.run_command

        def change_artifact(command, **kwargs):
            result = successful_run(command, **kwargs)
            if command[1] == str(self.exporter):
                (Path(command[3]) / "kernel.c").write_text("changed C\n")
            return result

        with patch.object(self, "run_command", side_effect=change_artifact):
            with self.assertRaisesRegex(RuntimeError, "artifact differs"):
                self.generate("changed-artifact", "--stage-only")
        self.assertFalse((self.root / "changed-artifact/generated").exists())
        self.assertEqual(
            self.installed.read_text(), "accepted package source\n")


if __name__ == "__main__":
    unittest.main()
