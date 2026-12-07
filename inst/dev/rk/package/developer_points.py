#!/usr/bin/env python3
"""Retain inputs and exact expected bits from the accepted developer library.

Usage: developer_points.py SCHEMA LIBRARY OUTPUT_JSON REFERENCE_JSON...
The legacy field mapping is reused from the accepted evidence driver.
"""
import ast
import ctypes as C
import hashlib
import json
import math
from pathlib import Path
import struct
import sys

schema_path, library, output, *references = map(Path, sys.argv[1:])
schema = json.loads(schema_path.read_text())
legacy = Path(__file__).parent.parent / "evidence/delays/check_compiled.py"
selected = {"number", "as_list", "one_component_layout", "with_defaults"}
definitions = [node for node in ast.parse(legacy.read_text()).body
               if isinstance(node, ast.FunctionDef) and node.name in selected]
exec(compile(ast.Module(body=definitions, type_ignores=[]), str(legacy), "exec"))
lib = C.CDLL(str(library.resolve()))
scalar = {"Float64": C.c_double, "Int64": C.c_int64, "Bool": C.c_bool}
signature = []
for name, kind in schema:
    if kind.startswith("Vector"):
        element = C.c_double if "Float64" in kind else C.c_int64
        signature += [C.POINTER(element), C.c_int64]
    else:
        signature.append(scalar[kind])
primal = lib.epinow2_observation
primal.argtypes = signature + [C.POINTER(C.c_double)]
primal.restype = C.c_int
derivative = lib.epinow2_observation_gradient
derivative.argtypes = signature + [C.POINTER(C.c_double)]
derivative.restype = None


def bits(xs):
    return b"".join(struct.pack("<d", x) for x in xs).hex()


def safe(x):
    if isinstance(x, float) and not math.isfinite(x):
        return "Inf" if x > 0 else "-Inf" if x < 0 else "NaN"
    if isinstance(x, list):
        return list(map(safe, x))
    if isinstance(x, dict):
        return {k: safe(v) for k, v in x.items()}
    return x


points = []
for reference in references:
    for group in json.loads(reference.read_text())["groups"]:
        for point in group["points"]:
            data = with_defaults(dict(group["data"], q=point["q"]))
            args, keep = [], []
            for name, kind in schema:
                x = data[name]
                if kind.startswith("Vector"):
                    element = C.c_double if "Float64" in kind else C.c_int64
                    values = list(map(number, as_list(x)))
                    values = list(map(float if element is C.c_double else int,
                                      values))
                    array = (element * len(values))(*values)
                    keep.append(array)
                    args.extend([array, len(array)])
                    data[name] = values
                else:
                    x = number(x)
                    x = bool(x) if kind == "Bool" else x
                    args.append(x)
                    data[name] = x
            value = C.c_double()
            status = primal(*args, C.byref(value))
            assert status == 0, (group["name"], point["point"], status)
            gradient = (C.c_double * len(data["q"]))()
            derivative(*args, gradient)
            points.append({
                "name": group["name"], "point": point["point"],
                "data": {k: data[k] for k, _ in schema if k != "q"},
                "q": data["q"], "value_bits": bits([value.value]),
                "gradient_bits": bits(gradient),
            })
output.write_text(json.dumps(safe({
    "library_sha256": hashlib.sha256(library.read_bytes()).hexdigest(),
    "legacy_mapping_sha256": hashlib.sha256(legacy.read_bytes()).hexdigest(),
    "schema": schema, "points": points,
}), allow_nan=False, indent=2) + "\n")
print("retained", len(points), "developer points and expected bits")
