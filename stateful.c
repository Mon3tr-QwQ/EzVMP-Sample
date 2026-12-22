#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned slots[2];
    unsigned tag;
} State;

#ifdef STATEFUL_RECOVERED_IR
/* The standalone test links these two bodies from recovered LLVM modules. */
extern unsigned recovered_step(State *, unsigned, void *);
extern unsigned recovered_round(State *, unsigned, void *);
static unsigned recovery_globals[STATEFUL_EPOCH_RVA / sizeof(unsigned) + 1];
#define epoch (*(volatile unsigned *)&recovery_globals[STATEFUL_EPOCH_RVA / sizeof(unsigned)])

static unsigned state_step(State *s, unsigned value) {
    return recovered_step(s, value, recovery_globals);
}

static unsigned state_round(State *s, unsigned value) {
    return recovered_round(s, value, recovery_globals);
}
#else
static volatile unsigned epoch;

#ifdef STATEFUL_MIXED
__declspec(dllexport) __declspec(noinline)
unsigned state_plain(State *s, unsigned value) {
    return (s->tag + 17u) ^ value;
}

__declspec(dllexport) __declspec(noinline)
unsigned state_blend(State *s, unsigned value) {
    s->tag += state_plain(s, value) ^ epoch;
    return value + s->tag;
}
#endif

__declspec(dllexport) __declspec(noinline)
unsigned state_step(State *s, unsigned value) {
#ifdef STATEFUL_MIXED
    value = state_blend(s, value);
#endif
    unsigned index = value & 1u;
    if (index) {
        s->slots[1] ^= s->slots[0] + epoch + value;
    } else {
        s->slots[0] += (s->slots[1] ^ epoch) - value;
    }
    ++epoch;
    return s->slots[index];
}

__declspec(dllexport) __declspec(noinline)
unsigned state_round(State *s, unsigned value) {
    unsigned result = state_step(s, value);
    if (value & 2u) {
        s->tag += result ^ s->slots[0];
    } else {
        s->tag ^= result + s->slots[1];
    }
    epoch += s->tag & 7u;
    return result ^ s->tag;
}
#endif

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    unsigned seed = strtoul(argv[1], NULL, 10);
    State s = {{seed, ~seed}, seed ^ 0xa53c91bdu};
    epoch = seed >> 1;
    for (unsigned i = 0; i < 8; ++i) {
        unsigned direct = state_step(&s, seed + i + 1u);
        unsigned nested = state_round(&s, seed + i);
        printf("%08x %08x %08x %08x %08x %08x\n",
               direct, nested, s.slots[0], s.slots[1], s.tag, epoch);
    }
    return 0;
}
