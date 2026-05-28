#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

// ==()(!!!)((== Nested Recursive Teaching Trap
// Defensive sandbox simulation. It never executes captured content.

#define WITNESSES 3
#define SCAR_SLOTS 16

typedef struct {
    uint16_t seed_packet;
    uint16_t scar_map;
    uint16_t last_delta;
    uint8_t witness[WITNESSES];
    uint8_t risk_score;
    uint32_t captures;
    bool no_bleed;
} TeachingTrap;

static uint16_t hash_pattern(const char *s) {
    uint16_t h = 0x5A5A;
    while (*s) {
        h ^= (uint8_t)(*s++);
        h = (uint16_t)((h << 5) | (h >> 11));
    }
    return h;
}

static uint8_t popcount16(uint16_t x) {
    uint8_t c = 0;
    while (x) { c += x & 1u; x >>= 1u; }
    return c;
}

void trap_init(TeachingTrap *t, uint16_t seed) {
    memset(t, 0, sizeof(*t));
    t->seed_packet = seed;
    t->no_bleed = true;
}

bool witness_vote(TeachingTrap *t, uint16_t delta) {
    // Three witnesses inspect different slices of the same delta.
    t->witness[0] = popcount16(delta & 0x00FF) > 3;
    t->witness[1] = popcount16(delta & 0x0F0F) > 3;
    t->witness[2] = popcount16(delta & 0xF0F0) > 3;
    return (t->witness[0] + t->witness[1] + t->witness[2]) >= 2;
}

void capture_and_teach(TeachingTrap *t, const char *pattern) {
    uint16_t observed = hash_pattern(pattern);
    uint16_t delta = observed ^ t->seed_packet;
    t->last_delta = delta;
    t->risk_score = popcount16(delta) * 6;
    t->captures++;

    printf("== left gate: normalized pattern hash 0x%04x\n", observed);
    printf("() seed pocket: baseline 0x%04x\n", t->seed_packet);
    printf("!!! witness: delta 0x%04x risk %u\n", delta, t->risk_score);

    if (witness_vote(t, delta)) {
        t->scar_map ^= (delta & 0xFFFF);
        t->seed_packet ^= (delta >> 1); // learning is folded, not copied raw
        printf("(( fold wall: taught scar_map=0x%04x seed=0x%04x\n", t->scar_map, t->seed_packet);
    } else {
        printf("(( fold wall: delta below teaching threshold; observe only\n");
    }

    printf("== right gate: REPORT_ONLY no_bleed=%s captures=%u\n\n", t->no_bleed ? "true" : "false", t->captures);
}

int main(void) {
    TeachingTrap trap;
    trap_init(&trap, 0x1000);

    printf("=== ==()(!!!)((== Nested Recursive Teaching Trap ===\n");
    printf("Defensive sandbox simulation. Capture, teach, report. No execution.\n\n");

    capture_and_teach(&trap, "unknown pattern: repeated boundary pressure");
    capture_and_teach(&trap, "known pattern: repeated boundary pressure");
    capture_and_teach(&trap, "new pattern: sharp phase inversion at edge");

    printf("FINAL REPORT { seed:0x%04x, scar:0x%04x, captures:%u, no_bleed:%s }\n",
           trap.seed_packet, trap.scar_map, trap.captures, trap.no_bleed ? "true" : "false");
    return 0;
}
