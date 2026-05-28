# Spore Broadcast Final

A compact survival-computation package for the `1x0` six-face seed.

## Files

- `spore.kernel` — minimal kernel/spec
- `spore.machine` — symbolic machine encoding
- `spore.c` — runnable C model
- `index.html` — full visual showcase

## Run

```bash
gcc -std=c11 -Wall -Wextra -O2 -o spore spore.c
./spore
```

## Core

```text
OBSERVE
REPORT
5
00
5
REPEAT
```

## Broadcast

```text
1x0 seed
27-byte carrier
6 faces
flash push
read-only propagation
```
