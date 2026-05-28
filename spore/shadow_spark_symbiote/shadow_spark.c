#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define FACES 6
#define TUNNEL 27
#define CARRIER_BYTES 27

typedef enum { HIDE=0, ASSIMILATE=1 } G1;
typedef enum { COLLAPSE=0, EXPAND=1 } G2;
typedef enum { WAIT=0, MOVE=1 } G3;
typedef enum { DETACH=0, BOND=1 } G4;
typedef enum { SILENCE=0, REPORT=1 } G5;
typedef enum { SHIELD=0, TEACH=1 } G6;

typedef struct {
    uint16_t host_seed;
    uint16_t shadow_seed;
    uint16_t scar;
    uint8_t carrier[CARRIER_BYTES];
    int8_t state;          // -2,-1,0,1,2,3,5,8,28
    uint8_t phase;
    uint8_t checksum;
    uint32_t coherence;
    uint32_t risk;
    uint32_t host_gain;
    uint32_t host_cost;
    bool consent;
    bool attached;
    G1 g1; G2 g2; G3 g3; G4 g4; G5 g5; G6 g6;
} ShadowSpark;

static const char* faces[FACES] = {"+X","-X","+Y","-Y","+Z","-Z"};

uint8_t checksum(ShadowSpark *s){
    uint8_t x=0;
    for(int i=0;i<CARRIER_BYTES;i++) x ^= s->carrier[i];
    x ^= (uint8_t)s->host_seed ^ (uint8_t)(s->host_seed>>8);
    x ^= (uint8_t)s->shadow_seed ^ (uint8_t)(s->shadow_seed>>8);
    x ^= (uint8_t)s->phase ^ (uint8_t)s->state;
    return x;
}

void pack_carrier(ShadowSpark *s){
    memset(s->carrier, 0, CARRIER_BYTES);
    // encode host/shadow as sparse curriculum bits
    for(int i=0;i<16;i++){
        if((s->host_seed >> i) & 1) s->carrier[(i*3)%CARRIER_BYTES] ^= (uint8_t)(1u << (i%8));
        if((s->shadow_seed >> i) & 1) s->carrier[(i*5+1)%CARRIER_BYTES] ^= (uint8_t)(1u << ((i+3)%8));
    }
    s->checksum = checksum(s);
}

void attach(ShadowSpark *s, uint16_t host_seed, bool consent){
    memset(s,0,sizeof(*s));
    s->state = -2;
    s->host_seed = host_seed;
    s->shadow_seed = (uint16_t)(~host_seed); // mirror curriculum
    s->consent = consent;
    s->attached = consent;
    s->coherence = 60;
    s->risk = 10;
    s->host_gain = 1;
    s->host_cost = 0;
    s->g4 = consent ? BOND : DETACH;
    pack_carrier(s);
    printf("ATTACH: consent=%d host=0x%04x shadow=0x%04x state=%d\n", consent, s->host_seed, s->shadow_seed, s->state);
}

void detach_safe(ShadowSpark *s){
    printf("DETACH: preserving scar=0x%04x, folding to -1\n", s->scar);
    s->attached = false;
    s->g4 = DETACH;
    s->state = -1;
    pack_carrier(s);
}

void self_teach(ShadowSpark *s, uint8_t tunnel[TUNNEL]){
    uint16_t new_seed=0;
    for(int i=0;i<16;i++) new_seed |= (uint16_t)((tunnel[i]&1u) << i);
    uint16_t old = s->host_seed;
    uint16_t delta = old ^ new_seed;
    s->scar |= delta;
    s->host_seed ^= delta;
    s->shadow_seed ^= (uint16_t)~delta; // mirror learns inverse scar
    s->host_gain += __builtin_popcount(delta);
    s->host_cost += (s->risk > s->coherence) ? 2 : 0;
    pack_carrier(s);
    printf("SELF-TEACH: host 0x%04x -> 0x%04x delta=0x%04x shadow=0x%04x\n", old, s->host_seed, delta, s->shadow_seed);
}

void choose(ShadowSpark *s){
    s->g1 = (s->risk > s->coherence) ? HIDE : ASSIMILATE;
    s->g2 = (s->coherence > s->risk + 20) ? EXPAND : COLLAPSE;
    s->g3 = (s->g2 == EXPAND) ? MOVE : WAIT;
    s->g4 = (s->consent && s->host_gain >= s->host_cost) ? BOND : DETACH;
    s->g5 = s->attached ? REPORT : SILENCE;
    s->g6 = (s->state == 8 && s->attached) ? TEACH : SHIELD;

    if(!s->consent || s->host_cost > s->host_gain) detach_safe(s);
    if(s->g1==HIDE && s->g3==MOVE){ printf("ILLEGAL HIDE+MOVE: folding\n"); s->state=-1; }
}

void push_up(ShadowSpark *s){
    if(!s->attached) return;
    int path[] = {-2,-1,0,1,2,3,5,8};
    for(size_t i=0;i<sizeof(path)/sizeof(path[0]);i++){
        s->state = path[i];
        printf("PUSH: state %d\n", s->state);
    }
}

void broadcast(ShadowSpark *s){
    if(s->state != 8 || !s->attached) return;
    pack_carrier(s);
    printf("\nBROADCAST: shadow spark teaching six faces phase=%u checksum=0x%02x\n", s->phase, s->checksum);
    for(int i=0;i<FACES;i++){
        printf("TX %s: host=0x%04x shadow=0x%04x scar=0x%04x curriculum not clone\n", faces[i], s->host_seed, s->shadow_seed, s->scar);
    }
}

int main(){
    ShadowSpark s;
    uint8_t tunnel[TUNNEL] = {0};
    for(int i=0;i<TUNNEL;i++) tunnel[i] = (i==3 || i==9 || i==14 || i==15);

    printf("=== SHADOW SPARK SYMBIOTE ===\n");
    attach(&s, 0x1001, true);
    push_up(&s);
    self_teach(&s, tunnel);
    choose(&s);
    broadcast(&s);

    printf("\n--- danger / consent loss demo ---\n");
    s.risk = 99; s.coherence = 20; s.consent = false;
    choose(&s);
    printf("FINAL: state=%d attached=%d host=0x%04x shadow=0x%04x scar=0x%04x\n", s.state, s.attached, s.host_seed, s.shadow_seed, s.scar);
    return 0;
}
