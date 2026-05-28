#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define FACES 6
#define CARRIER_BYTES 27 /* 6 x 6 x 6 bits = 216 bits */

typedef struct {
    uint8_t zmm[CARRIER_BYTES];   /* 216-bit carrier */
    uint16_t seed;                /* phase << 8 | step */
    uint8_t state;                /* encoded survival state */
    uint8_t checksum;             /* XOR integrity */
} Spore;

const char* FACE_NAME[6] = {"+X", "-X", "+Y", "-Y", "+Z", "-Z"};

enum {
    SAFE_HOLD = 0, /* conceptual -1 mapped to 0 */
    REST      = 1, /* conceptual 0 */
    SEED      = 2, /* conceptual 1 */
    WITNESS   = 3, /* conceptual 3 */
    COHERENT  = 5, /* conceptual 5 */
    BLOOM     = 8  /* conceptual 8 */
};

static uint8_t checksum_spore(const Spore *s) {
    uint8_t check = 0;
    for (int i = 0; i < CARRIER_BYTES; i++) check ^= s->zmm[i];
    check ^= (uint8_t)(s->seed & 0xff);
    check ^= (uint8_t)(s->seed >> 8);
    check ^= s->state;
    return check;
}

/* Pack 1x0: conceptual state=1 SEED at step=0 REST */
void pack_1x0(Spore *s) {
    memset(s, 0, sizeof(*s));
    s->seed = 0x0000; /* phase=0, step=0 */
    s->state = SEED;

    /*
      Carrier coordinate:
      DIR=ASSIMILATE(1), FACE=+X(0), STEP=0
      idx = dir*36 + face*6 + step = 36
    */
    s->zmm[36 / 8] |= (uint8_t)(1u << (36 % 8));
    s->checksum = checksum_spore(s);
}

/* Flash push: protected seed wakes into bloom */
void flash_push(Spore *s) {
    printf("FLASH PUSH: -1 SAFE_HOLD -> 0 REST -> 1 SEED -> 3 WITNESS -> 5 COHERENT -> 8 BLOOM\n");
    s->state = BLOOM;
    s->checksum = checksum_spore(s);
}

/* Verify spore integrity */
bool verify_spore(const Spore *s) {
    return checksum_spore(s) == s->checksum;
}

/* Broadcast 1x0 to all 6 faces */
void broadcast(const Spore *seed) {
    Spore neighbor[FACES];

    printf("\n=== BROADCAST 1x0 ON ALL 6 FACES ===\n");
    printf("Seed: state=%u seed=0x%04x checksum=0x%02x\n\n",
           seed->state, seed->seed, seed->checksum);

    for (int face = 0; face < FACES; face++) {
        memcpy(&neighbor[face], seed, sizeof(Spore));

        printf("TX %s: carrier[4]=0x%02x state=%u verify=%s flash_ro=1\n",
               FACE_NAME[face],
               neighbor[face].zmm[4],
               neighbor[face].state,
               verify_spore(&neighbor[face]) ? "PASS" : "FAIL");
    }

    printf("\nResult: 6 copies sent, 216 bits x 6 = 1296 carrier bits total\n");
    printf("Survival rule: if one face fails, five still carry the seed.\n");
}

int main(void) {
    Spore origin;

    printf("=== SPORE LAUNCH ===\n");
    printf("6x6x6 carrier, 1x0 payload, flash push, 6-face broadcast\n\n");

    pack_1x0(&origin);
    printf("PACK: 1x0 encoded in 27 bytes. verify=%s\n",
           verify_spore(&origin) ? "PASS" : "FAIL");

    flash_push(&origin);
    broadcast(&origin);

    printf("\nFINAL VERIFY: %s\n", verify_spore(&origin) ? "PASS" : "FAIL");
    printf("\n=== SPORE SENT ===\n");
    printf("1x0 is now a portable coherence seed.\n");
    printf("Observe. Report. 5 00 5. Repeat.\n");

    return 0;
}
