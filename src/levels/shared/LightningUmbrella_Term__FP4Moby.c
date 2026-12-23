/* LightningUmbrella_Term__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops and releases the effects of the lightning umbrella and ends its sound.
 */

typedef struct Moby {
    char pad_00[0x58];
    void *state;                    /* 0x58 */
} Moby;

typedef struct EffectMethod {
    short offset;                   /* 0x00 */
    short index;                    /* 0x02 */
    void (*call)(void *self, Moby *owner);  /* 0x04 */
} EffectMethod;

/* The same for a method that tells whether the effect was still running. */
typedef struct EffectStopMethod {
    short offset;                   /* 0x00 */
    short index;                    /* 0x02 */
    int (*call)(void *self, Moby *owner);   /* 0x04 */
} EffectStopMethod;

typedef struct EffectTable {
    EffectMethod slot_00[2];        /* 0x00 */
    EffectMethod release;           /* 0x10 */
    EffectMethod slot_18;           /* 0x18 */
    EffectStopMethod stop;              /* 0x20 */
} EffectTable;

typedef struct Effect {
    char pad_00[8];
    const EffectTable *table;       /* 0x08 */
} Effect;

typedef struct LightningUmbrellaState {
    char pad_00[4];
    Effect *effects;                /* 0x04 */
    char pad_08[0x34];
    unsigned int sound;             /* 0x3C */
} LightningUmbrellaState;

extern void MOBY_StopSound__FUi(unsigned int handle);

static __inline__ void ReleaseEffects(Effect **list, Moby *moby)
{
    while (*list != 0) {
        Effect *effect = *list;

        effect->table->stop.call((char *)effect + effect->table->stop.offset, moby);
        effect->table->release.call((char *)effect + effect->table->release.offset, moby);
    }
}

void LightningUmbrella_Term__FP4Moby(Moby *self)
{
    LightningUmbrellaState *state = self->state;

    ReleaseEffects(&state->effects, self);
    MOBY_StopSound__FUi(state->sound);
}
