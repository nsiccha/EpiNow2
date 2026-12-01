#!/usr/bin/env python3
"""Write the ordinary static Enzyme wrapper for an emitted portable RK cut.

Usage: make_wrapper.py SCHEMA_JSON INCLUDE NAME OUTPUT_CPP

For the portable function NAME(inputs..., double* value) it adds
NAME_value(inputs...), which returns NaN on a nonzero status, and
NAME_gradient(inputs..., double* dq), which zeroes dq and asks Enzyme for the
reverse derivative with only q active (enzyme_dup) and every other argument
constant (enzyme_const). No derivative is written by hand; no runtime activity.
"""
import json
import sys

schema_path, include, name, output_path = sys.argv[1:]
schema = json.load(open(schema_path))
assert schema[0] == ["q", "Vector{Float64}"], "q must be the first input"
scalar = {"Float64": "double", "Int64": "int64_t", "Bool": "bool"}

params, args, activity = [], [], []
for field, typ in schema:
    if typ.startswith("Vector{"):
        element = scalar[typ[len("Vector{"):-1]]
        params += [f"const {element}* rk_{field}_data", f"int64_t rk_{field}_size"]
        args += [f"rk_{field}_data", f"rk_{field}_size"]
        if field == "q":
            activity += ["enzyme_dup,rk_q_data,dq", "enzyme_const,rk_q_size"]
        else:
            activity += [f"enzyme_const,rk_{field}_data", f"enzyme_const,rk_{field}_size"]
    else:
        params.append(f"{scalar[typ]} rk_{field}")
        args.append(f"rk_{field}")
        activity.append(f"enzyme_const,rk_{field}")

signature, call = ",".join(params), ",".join(args)
text = f"""#include "{include}"
extern "C" {{
extern int enzyme_dup, enzyme_const;
void __enzyme_autodiff(void*, ...);
double {name}_value({signature}) {{ double value=0; int status={name}({call},&value); return status ? NAN : value; }}
void {name}_gradient({signature},double* dq) {{ for(int64_t i=0;i<rk_q_size;++i)dq[i]=0; __enzyme_autodiff((void*){name}_value,{",".join(activity)}); }}
}}
"""
with open(output_path, "w") as out:
    out.write(text)
print("wrote", output_path, "inputs", len(schema))
