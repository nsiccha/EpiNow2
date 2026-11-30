"""Mark every defined function in post-AD LLVM for AddressSanitizer.

Only instrumentation attributes change; Enzyme's output is kept separately.
UBSan cannot recover source-level arithmetic checks from this LLVM input.
"""
from pathlib import Path
import re
import sys

source, target = map(Path, sys.argv[1:])
text = source.read_text()
definitions = re.findall(r"^define .*", text, flags=re.MULTILINE)
groups = set()
for definition in definitions:
    match = re.search(r" #(\d+)\b", definition)
    if not match:
        raise ValueError("Function lacks an attribute group: " + definition)
    groups.add(match.group(1))
if not definitions:
    raise ValueError("No LLVM function definitions found")
for group in groups:
    pattern = r"^(attributes #" + group + r" = \{)(.*)$"
    match = re.search(pattern, text, flags=re.MULTILINE)
    if not match or "sanitize_address" in match.group(2):
        raise ValueError("Missing or already instrumented group " + group)
    text = re.sub(pattern, r"\1 sanitize_address\2", text,
                  count=1, flags=re.MULTILINE)
target.write_text(text)
print(f"Marked {len(definitions)} functions in {len(groups)} attribute groups")
