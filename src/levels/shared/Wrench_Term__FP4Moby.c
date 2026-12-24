/* Wrench_Term__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts the wrench down: removes its glow, stops its sound and ends every
 * effect that is still attached to it.
 */

typedef struct Moby Moby;
typedef struct EffectCallback EffectCallback;

typedef struct EffectCallbackVtbl {
    char pad_00[0x10];
    short removeDelta;              /* 0x10 */
    short removeIndex;
    void (*remove)(void *self, Moby *moby); /* 0x14 */
    char pad_18[8];
    short endDelta;                 /* 0x20 */
    short endIndex;
    int (*end)(void *self, Moby *moby);    /* 0x24 */
} EffectCallbackVtbl;

struct EffectCallback {
    char pad_00[8];
    EffectCallbackVtbl *vtbl;       /* 0x08 */
};

typedef struct EffectCallbackManager {
    EffectCallback *head;           /* 0x00 */
} EffectCallbackManager;

typedef struct WrenchState {
    char pad_000[0x108];
    unsigned int powerSound;        /* 0x108 */
    EffectCallbackManager effects;  /* 0x10C */
} WrenchState;

struct Moby {
    char pad_00[0x58];
    WrenchState *state;             /* 0x58 */
};

extern unsigned char D_L03_002967E5;

extern void Wrench_RemoveGlow__FP4Moby(Moby *moby);
extern void MOBY_StopSound__FUi(unsigned int handle);

static __inline__ void EndEffects(EffectCallbackManager *self, Moby *moby)
{
    while (self->head != 0) {
        EffectCallback *effect = self->head;

        effect->vtbl->end((char *)effect + effect->vtbl->endDelta, moby);
        effect->vtbl->remove((char *)effect + effect->vtbl->removeDelta, moby);
    }
}

void Wrench_Term__FP4Moby(Moby *self)
{
    WrenchState *state = self->state;

    Wrench_RemoveGlow__FP4Moby(self);
    MOBY_StopSound__FUi(state->powerSound);
    EndEffects(&state->effects, self);
    D_L03_002967E5 = 0;
}
