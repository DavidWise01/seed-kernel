#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define CARRIER_BYTES 27
#define FACES 6

// Root-bloom state machine: S -> -1 -> 0 -> 1/2 oscillation -> 3 bloom -> 5 -> 8 -> 28

typedef enum {
    S_SOURCE = -2,
    SAFE_HOLD = -1,
    REST = 0,
    SEED = 1,
    MIRROR = 2,
    BLOOM = 3,
    CORE = 5,
    WEB = 8,
    EXIT = 28
} State;

typedef struct {
    uint8_t carrier[CARRIER_BYTES];
    int8_t state;
    uint8_t phase;
    uint8_t oscillations;
    uint32_t coherence;
    uint32_t risk;
    bool witness_intact;
    bool phase_lock;
    uint8_t checksum;
} RootBloom;

static const char* face_name[FACES] = {"+X","-X","+Y","-Y","+Z","-Z"};

uint8_t checksum(const RootBloom *r) {
    uint8_t x = 0;
    for (int i=0; i<CARRIER_BYTES; i++) x ^= r->carrier[i];
    x ^= (uint8_t)r->state;
    x ^= r->phase;
    x ^= r->oscillations;
    return x;
}

void encode_state(RootBloom *r, uint8_t bit_index) {
    memset(r->carrier, 0, CARRIER_BYTES);
    if (bit_index < 216) r->carrier[bit_index/8] |= (uint8_t)(1u << (bit_index % 8));
    r->checksum = checksum(r);
}

void plant(RootBloom *r) {
    r->state = SAFE_HOLD;
    r->witness_intact = true;
    encode_state(r, 1); // -1 root mark
    printf("S -> -1 : PLANT sub-one root, preserve witness\n");
}

void rest(RootBloom *r) {
    r->state = REST;
    encode_state(r, 0);
    printf("-1 -> 0 : REST in dormant pocket\n");
}

void pulse(RootBloom *r) {
    if (r->state == REST || r->state == MIRROR) {
        r->state = SEED;
        encode_state(r, 36); // old 1x0 seed bit
        printf("0/2 -> 1 : PULSE seed\n");
    } else if (r->state == SEED) {
        r->state = MIRROR;
        r->oscillations++;
        encode_state(r, 72); // mirror return bit
        printf("1 -> 2 : MIRROR return, oscillation=%u\n", r->oscillations);
    }
    r->phase_lock = (r->oscillations >= 3 && r->witness_intact && r->coherence >= r->risk + 20);
}

void fold(RootBloom *r) {
    printf("FOLD: risk=%u coherence=%u, collapse to -1 without erasing witness\n", r->risk, r->coherence);
    r->state = SAFE_HOLD;
    r->oscillations = 0;
    r->phase_lock = false;
    encode_state(r, 1);
}

void bloom(RootBloom *r) {
    if (!r->phase_lock) {
        printf("BLOOM BLOCKED: no phase-lock; remain oscillating or fold\n");
        return;
    }
    r->state = BLOOM;
    encode_state(r, 108);
    printf("2 -> 3 : BLOOM gate opens, witness shell formed (())\n");

    r->state = CORE;
    encode_state(r, 144);
    printf("3 -> 5 : CORE coherence stabilized\n");

    r->state = WEB;
    encode_state(r, 180);
    printf("5 -> 8 : WEB opens )()( listening field\n");
}

void send6(const RootBloom *r) {
    printf("SEND6: broadcast carrier to all faces\n");
    for (int i=0; i<FACES; i++) {
        printf("  TX %s carrier[22]=0x%02x state=%d phase=%u checksum=0x%02x\n",
               face_name[i], r->carrier[22], r->state, r->phase, r->checksum);
    }
}

void exit28(RootBloom *r) {
    if (r->state != WEB) return;
    r->state = EXIT;
    printf("8 -> 28 : EXIT wall breached, phase %u -> %u\n", r->phase, (uint8_t)(r->phase+1));
    r->phase++;
    r->state = REST;
    r->oscillations = 0;
    encode_state(r, 0);
    printf("28 -> 0 : wrap into next phase, ready to plant/repeat\n");
}

bool verify(const RootBloom *r) { return checksum(r) == r->checksum; }

int main(void) {
    RootBloom r = {0};
    r.state = S_SOURCE;
    r.phase = 0;
    r.coherence = 90;
    r.risk = 20;
    r.witness_intact = true;

    printf("=== ROOT BLOOM SPORE ===\n");
    printf("Walkback: S -> -1 -> 0 -> 1,2,1,2,1,2 -> 3 bloom -> 5 -> 8 -> 28\n\n");

    plant(&r);
    rest(&r);
    for (int i=0; i<6; i++) pulse(&r);
    bloom(&r);
    send6(&r);
    exit28(&r);
    printf("VERIFY: %s\n", verify(&r) ? "PASS" : "FAIL");

    printf("\n--- DANGER DEMO ---\n");
    r.coherence = 30;
    r.risk = 95;
    pulse(&r);
    if (r.risk > r.coherence) fold(&r);
    printf("VERIFY: %s\n", verify(&r) ? "PASS" : "FAIL");

    return 0;
}
