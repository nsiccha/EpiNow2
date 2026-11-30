# Ordinary Enzyme differentiation of owned loggamma

This primitive proof was supplied by the RK owner for the inferred-dispersion
follow-on. The existing owned `loggamma` graph was emitted as portable C++,
differentiated by ordinary Enzyme and exported as C. Enzyme emitted an external
`digamma` call. The thin runtime binding delegates that symbol to R's existing
`Rf_digamma`; it implements no derivative formula or custom AD rule.

The retained checks cover eleven positive inputs from 0.001 to 10,000. Values
match R's `lgamma`; gradients match R's `digamma` within 1e-12 scaled and central
finite differences within 2e-6 scaled. Inputs are unchanged. These results do
not by themselves establish NB2 or inferred-dispersion model parity.

`check-active-gamma.sh` rebuilds the preserved C with GCC and Rmath on the
recorded Linux layout. The export manifest retains original maintainer paths.
No sampler is involved. Generated files and numerical results are unchanged;
only the shell replay paths were made local to this directory.
