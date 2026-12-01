#!/usr/bin/env python3
"""Write reference points as a Julia include file of typed NamedTuples.

Usage: julia_inputs.py SCHEMA_JSON REFERENCE_JSON OUTPUT_JL
Each point becomes one NamedTuple in schema order, with q taken from the
point and every other input from its group's data. An input a group's data
omits is left out; the native checks fill it from the model's fixture, where
every switchable input is off. Data only; no model code.
"""
import json
import math
import sys

schema_path, reference_path, output_path = sys.argv[1:]
schema = json.load(open(schema_path))
reference = json.load(open(reference_path))


def number(value):
    if value is None or value == "Inf":
        return math.inf
    if value == "-Inf":
        return -math.inf
    return value


def literal(value, typ):
    if typ.startswith("Vector"):
        value = value if isinstance(value, list) else [value]
        element = "Float64" if "Float64" in typ else "Int64"
        return element + "[" + ", ".join(literal(v, element) for v in value) + "]"
    if typ == "Float64":
        value = float(number(value))
        if math.isinf(value):
            return "Inf" if value > 0 else "-Inf"
        return repr(value)
    if typ == "Bool":
        return "true" if value else "false"
    return "Int64(" + str(int(value)) + ")"


rows = []
for group in reference["groups"]:
    for point in group["points"]:
        data = dict(group["data"], q=point["q"])
        fields = ", ".join(name + " = " + literal(data[name], typ) for name, typ in schema
                           if name in data)
        rows.append('    ("' + group["name"] + '", "' + point["point"] + '", (; ' + fields + ")),")
with open(output_path, "w") as out:
    out.write("points = [\n" + "\n".join(rows) + "\n]\n")
print(len(rows), "points written")
