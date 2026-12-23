/* ShockRocketShotGroundFX_Term__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops and releases every effect still attached to the ground effect.
 *
 * Adapted from rac-sac-decomp src/levels/26_damrace/EnemyEliteCar_Term__FP4Moby.c.
 */

typedef struct Moby {
    char pad_00[0x58];
    void *state;                    /* 0x58 */
} Moby;

/* One virtual method: the adjustment of the object, then the function. */
typedef struct EffectMethod {
    short offset;
    short pad_02;
    void (*call)(void *self, Moby *owner);
} EffectMethod;

typedef struct EffectEndMethod {
    short offset;
    short pad_02;
    int (*call)(void *self, Moby *owner);
} EffectEndMethod;

typedef struct EffectTable {
    EffectMethod slot0;
    EffectMethod slot1;
    EffectMethod release;           /* 0x10 */
    EffectMethod slot3;
    EffectEndMethod stop;           /* 0x20 */
} EffectTable;

/* Something attached to a moby, released with it. */
typedef struct Effect {
    int unk_00[2];
    const EffectTable *table;       /* 0x08 */
} Effect;

typedef struct GroundFXState {
    Effect *effects;                /* 0x00 */
} GroundFXState;

static __inline__ void ReleaseEffects(Effect **list, Moby *moby)
{
    while (*list) {
        Effect *e = *list;

        e->table->stop.call((char *)e + e->table->stop.offset, moby);
        e->table->release.call((char *)e + e->table->release.offset, moby);
    }
}

void ShockRocketShotGroundFX_Term__FP4Moby(Moby *self)
{
    GroundFXState *state = self->state;

    ReleaseEffects(&state->effects, self);
}
