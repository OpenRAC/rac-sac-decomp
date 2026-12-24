/* HighStakesGBClank_Term__FP4Moby -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends every effect still attached to Clank and gives his electric arcs back to
 * their pool.
 */

typedef struct Moby Moby;
typedef struct EffectCallback EffectCallback;

typedef struct EffectCallbackVtbl {
    char pad_00[0x10];
    short releaseDelta;            /* 0x10 */
    short pad_12;
    void (*release)(void *self, Moby *moby);  /* 0x14 */
    char pad_18[8];
    short stopDelta;               /* 0x20 */
    short pad_22;
    int (*stop)(void *self, Moby *moby);      /* 0x24 */
} EffectCallbackVtbl;

struct EffectCallback {
    char pad_00[8];
    EffectCallbackVtbl *vtbl;      /* 0x08 */
};

typedef struct ClankState {
    EffectCallback *effects;       /* 0x00 */
    char pad_04[0xC];
    struct Electric_Data *electric[10];  /* 0x10 */
} ClankState;

struct Moby {
    char pad_00[0x58];
    ClankState *state;             /* 0x58 */
};

extern void Electric_FreePooledData__FP13Electric_Data(struct Electric_Data *data);

void HighStakesGBClank_Term__FP4Moby(Moby *self)
{
    ClankState *state = self->state;
    EffectCallback *effect;
    int i;

    while (state->effects != 0) {
        effect = state->effects;
        effect->vtbl->stop((char *)effect + effect->vtbl->stopDelta, self);
        effect->vtbl->release((char *)effect + effect->vtbl->releaseDelta, self);
    }
    for (i = 0; i < 10; i++) {
        Electric_FreePooledData__FP13Electric_Data(state->electric[i]);
    }
}
