# Root Bloom Spore

Walks the 1x0 spore broadcast model backward into sub-one planting and forward into bloom.

Sequence:

```text
S -> -1 -> 0 -> 1 -> 2 -> 1 -> 2 -> 1 -> 2 -> 3 -> 5 -> 8 -> 28 -> phase++
```

Files:

- `root_bloom.kernel` — compact kernel spec
- `root_bloom.machine` — pseudo machine encoding
- `root_bloom.c` — runnable C state model
- `index.html` — visual longform page

Compile:

```bash
gcc -Wall -Wextra -O2 -o root_bloom root_bloom.c
./root_bloom
```
