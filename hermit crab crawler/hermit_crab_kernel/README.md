# Hermit Crab Kernel

A bounded survival-computation model.

Core sequence:

```text
S → -2 → -1 → 0 → 1 ↔ 2 → 3 → ∞ candidate → bound(.01, vector|quad) → +2 → no-bleed → -1 → -2 → repeat
```

Principles:

- `-2` is the hermit shell: a nested listener below action.
- `-1` is the safety anchor.
- `0` is rest.
- `1/2` is oscillating seed/pair agreement.
- `3` is bloom.
- `∞` is only a candidate field; execution is bounded.
- `.01` tick is one local vector or quad.
- No bleed across boundaries.
- Danger folds to `-1`; terminal threat nests at `-2`.

Files:

- `hermit_crab.kernel` — kernel law/spec.
- `hermit_crab.machine` — symbolic bytecode.
- `hermit_crab.c` — runnable C model.
- `index.html` — interactive showcase.
