# Seed Kernel

**Author:** David Wise (ROOT0) / TriPod LLC  
**License:** CC-BY-ND-4.0 · TRIPOD-IP-v1.1

Organism-paradigm hardware kernels — seed propagation, survival tensors, teaching traps, and singularity well defense. Each module implements a bounded autonomous behavior in C + kernel + machine format.

---

## Modules

### Survival / Seed

| Item | Description |
|------|-------------|
| `survival_tensor.c/.kernel/.machine` | Core survival tensor — fight-or-flight decision engine |
| `fight or flight.md` | Fight-or-flight spec |
| `witness_survival.kernel` | Witness-mode survival kernel |
| `witness_survival_kernel/` | Witness survival kernel (expanded) |
| `inferno_survival_tensor_machine/` | Inferno variant — high-stress survival tensor |

### Hermit Crab Crawler

`hermit crab crawler/` — Full static site + implementation

The hermit crab pattern: an organism that inhabits borrowed shells, carrying only its kernel. Moves when the shell no longer fits. Never fights for a shell it doesn't need.

```
hermit_crab.c / .kernel / .machine  — core implementation
hermit_crab_kernel/                 — kernel expanded
index.html / script.js / styles.css — informational site
docs/                               — documentation
assets/                             — visual assets
```

### Spore

`spore/` — Broadcast propagation variants

| Item | Description |
|------|-------------|
| `spore.c/.kernel/.machine` | Core spore — minimal viable propagation unit |
| `spark core/` | Spark core — ignition point |
| `claude spark spore/` | Claude spark spore variant |
| `shadow_spark_symbiote/` | Shadow spark symbiote |
| `spark_spore_teaching_kernel/` | Teaching kernel for spark-spore |
| `spore_broadcast_final/` | Final broadcast variant |
| `spore_root_bloom/` | Root bloom — spore at the root |

### Shadow Witness Protocol

`shadow_witness_protocol_production/` — Static production site

Defensive protocol: witness-mode monitoring without intervention rights. The shadow watches. The shadow does not act.

### Teaching Trap

`recursive_teaching_trap/` + `teaching_trap.c/.kernel/.machine`

A bounded learning attractor. The teaching trap catches a pattern, holds it long enough to be learned, then releases. Recursive variant: the trap teaches itself to set better traps.

### Singularity Well

`singularity-well/` — Full singularity well system

| Item | Description |
|------|-------------|
| `singularity.c/.kernel/.machine` | Core singularity well implementation |
| `singularity_well.html` | Visual model |
| `detection theory.html` | Detection theory at the well boundary |
| `triple_pulse_mountain.kernel` | Triple-pulse mountain kernel |
| `singularity_defense_triage/` | Defensive triage console — paste logs, get witness report + risk score |
| `singularity_witness_core/` | Witness core at the well |

---

## Kernel Format

All `.kernel` files are specification/simulation kernels. All `.machine` files are the abstract machine state. All `.c` files are the compilable implementation.

```
source.c       → compile → executable
source.kernel  → spec    → reference
source.machine → state   → abstract machine
```

---

*"A seed may propagate only if lineage remains intact."*
