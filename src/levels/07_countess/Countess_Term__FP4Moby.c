/* Countess_Term__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops and releases every effect that is still in the list of the countess.
 */

typedef struct Moby Moby;
typedef struct Effect Effect;

typedef struct EffectVTable {
    char pad_00[0x10];
    short releaseDelta;                         /* 0x10 */
    short releaseIndex;                         /* 0x12 */
    void (*release)(void *self, Moby *moby);    /* 0x14 */
    char pad_18[8];
    short stopDelta;                            /* 0x20 */
    short stopIndex;                            /* 0x22 */
    int (*stop)(void *self, Moby *moby);        /* 0x24 */
} EffectVTable;

struct Effect {
    char pad_00[8];
    const EffectVTable *vtable;      /* 0x08 */
};

typedef struct EffectList {
    Effect *first;                   /* 0x00 */
} EffectList;

struct Moby {
    char pad_00[0x58];
    EffectList *effects;             /* 0x58 */
};

static __inline__ void StopEffect(Effect *effect, Moby *moby)
{
    effect->vtable->stop((char *)effect + effect->vtable->stopDelta, moby);
}

static __inline__ void ReleaseEffect(Effect *effect, Moby *moby)
{
    effect->vtable->release((char *)effect + effect->vtable->releaseDelta, moby);
}

void Countess_Term__FP4Moby(Moby *moby)
{
    EffectList *effects = moby->effects;

    while (effects->first != 0) {
        Effect *effect = effects->first;

        StopEffect(effect, moby);
        ReleaseEffect(effect, moby);
    }
}
