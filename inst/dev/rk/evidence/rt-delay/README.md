# Breakpoint Rt and reporting-delay comparison

This directory preserves the model owner's fixed-point comparison receipts,
fixtures, independent R oracle and reference scripts. No sampler chains ran.
The authored RK model is being consolidated with the GP and NB2 increments
into the shared downstream graph; this evidence is an archival checkpoint,
not a second maintained model implementation.

The 27 upstream Stan points agree in density differences within 1.14e-13.
The largest gradient difference is 0.00123554. The diagnostic reconstructs it
from upstream's implicit growth sensitivity versus finite Newton AD, leaving
a maximum residual of 6.50e-10. These are attributed differences, not exact
gradient equality.

`receipt.json` and `provenance.json` retain original paths and hashes. The
scripts are preserved unchanged and refer to the owner's original generated
artifacts. They are not yet a self-contained rebuild driver for this checkout.
