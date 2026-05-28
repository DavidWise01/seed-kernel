#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define DT 0.01f
#define MAX_PRESSURE 100

typedef enum { DOMAIN_VECTOR=0, DOMAIN_QUAD=1 } Domain;
typedef enum { MODE_REFLECT=0, MODE_CLAMP=1, MODE_FOLD=2, MODE_NEST=3 } BoundaryMode;
typedef enum {
    S_SUBSTRATE=-3,
    S_HERMIT=-2,
    S_ANCHOR=-1,
    S_REST=0,
    S_SEED=1,
    S_PAIR=2,
    S_BLOOM=3,
    S_COHERENCE=5,
    S_WEB=8,
    S_PHASE=28
} State;

typedef struct {
    State state;
    Domain domain;
    BoundaryMode boundary;
    float tick;
    int coherence;
    int risk;
    int subspace_pressure;
    int bleed;
    int phase;
    bool witness;
    bool nested;
} Crab;

static const char* state_name(State s) {
    switch(s) {
        case S_SUBSTRATE: return "S substrate";
        case S_HERMIT: return "-2 hermit shell";
        case S_ANCHOR: return "-1 anchor";
        case S_REST: return "0 rest";
        case S_SEED: return "1 seed";
        case S_PAIR: return "2 pair";
        case S_BLOOM: return "3 bloom";
        case S_COHERENCE: return "5 coherence";
        case S_WEB: return "8 web";
        case S_PHASE: return "28 phase gate";
        default: return "unknown";
    }
}

void observe(Crab *c, int external_wave) {
    c->subspace_pressure = external_wave / 2 + c->risk / 3;
    c->witness = true;
    printf("OBSERVE: subspace pressure=%d\n", c->subspace_pressure);
}

void report(Crab *c) {
    printf("REPORT: state=%s coherence=%d risk=%d phase=%d domain=%s\n",
           state_name(c->state), c->coherence, c->risk, c->phase,
           c->domain == DOMAIN_VECTOR ? "VECTOR" : "QUAD");
}

void enforce_no_bleed(Crab *c) {
    if (c->bleed <= 0) {
        printf("BOUNDARY: clean, no bleed\n");
        return;
    }

    if (c->risk > c->coherence + 30) c->boundary = MODE_NEST;
    else if (c->risk > c->coherence) c->boundary = MODE_FOLD;
    else if (c->bleed > 20) c->boundary = MODE_CLAMP;
    else c->boundary = MODE_REFLECT;

    switch(c->boundary) {
        case MODE_REFLECT:
            printf("BOUNDARY: REFLECT noise inward\n");
            c->bleed = 0;
            break;
        case MODE_CLAMP:
            printf("BOUNDARY: CLAMP overflow at wall\n");
            c->bleed = 0;
            break;
        case MODE_FOLD:
            printf("BOUNDARY: FOLD danger to -1 anchor\n");
            c->state = S_ANCHOR;
            c->bleed = 0;
            break;
        case MODE_NEST:
            printf("BOUNDARY: NEST terminal threat at -2 shell\n");
            c->state = S_HERMIT;
            c->nested = true;
            c->bleed = 0;
            break;
    }
}

void bounded_bloom(Crab *c) {
    printf("BOUND: dt=%.2f, execution limited to one %s\n", c->tick,
           c->domain == DOMAIN_VECTOR ? "vector" : "quad");

    if (c->coherence > c->risk + 20) {
        c->state = S_BLOOM;
        printf("BLOOM: 3 visible emergence\n");
        c->state = S_WEB;
        printf("WEB: 8 extension candidate\n");
        c->bleed = (c->risk > 40) ? 12 : 0;
    } else {
        c->state = S_ANCHOR;
        printf("FOLD: insufficient coherence, return -1\n");
    }

    enforce_no_bleed(c);
}

void tick(Crab *c, int external_wave) {
    printf("\n-- TICK %.2f --\n", c->tick);
    observe(c, external_wave);
    report(c);

    if (c->subspace_pressure > c->coherence + 40) {
        c->state = S_HERMIT;
        c->nested = true;
        printf("-2 LISTEN: danger-before-danger detected, stay nested\n");
        return;
    }

    c->nested = false;
    c->state = S_ANCHOR; printf("ANCHOR: -1 safety gravity\n");
    c->state = S_REST;   printf("WAKE: 0 clear frame\n");
    c->state = S_SEED;   printf("SEED: 1 live pulse\n");

    for (int i=0; i<3; i++) {
        c->state = (i % 2 == 0) ? S_PAIR : S_SEED;
        printf("OSCILLATE: %s\n", state_name(c->state));
    }

    c->domain = (c->phase % 2 == 0) ? DOMAIN_VECTOR : DOMAIN_QUAD;
    bounded_bloom(c);

    if (c->state == S_WEB && c->coherence > c->risk + 50) {
        c->phase++;
        printf("PHASE++: coherence carried through bounded bloom, phase=%d\n", c->phase);
    }

    c->state = S_ANCHOR;
    printf("RETURN: -1 anchor\n");
    c->state = S_HERMIT;
    c->nested = true;
    printf("NEST: -2 hermit shell, listening below action\n");
}

int main(void) {
    Crab c = {
        .state = S_HERMIT,
        .domain = DOMAIN_VECTOR,
        .boundary = MODE_FOLD,
        .tick = DT,
        .coherence = 85,
        .risk = 20,
        .subspace_pressure = 0,
        .bleed = 0,
        .phase = 0,
        .witness = false,
        .nested = true
    };

    printf("=== HERMIT CRAB KERNEL ===\n");
    printf("Nested at -2, listens in subspace, blooms only inside .01 bounded vector/quad cells.\n");
    printf("No bleed at boundaries. Carry the pocket universe.\n");

    tick(&c, 10);
    c.risk = 95; c.coherence = 30;
    tick(&c, 90);
    c.risk = 25; c.coherence = 95;
    tick(&c, 5);

    printf("\n=== COMPLETE ===\n");
    return 0;
}
