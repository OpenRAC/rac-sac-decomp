/* GadgetBotRappel_Term__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the effects attached to a rappel point and stops its sound.
 * The result of the stop method of an effect is not used.
 * Adapted from rac-sac-decomp src/levels/26_damrace/EnemyEliteCar_Term__FP4Moby.c.
 */

struct Moby;

struct ForceRope;

typedef struct RappelState {
    float speed;                    /* 0x00 */
    float accel;                    /* 0x04 */
    int unk_08;
    struct ForceRope *rope;         /* 0x0C */
    struct RappelEffect *effects;   /* 0x10 */
    unsigned int sound;             /* 0x14 */
} RappelState;

typedef struct EffectMethod { short offset, pad_02; void (*call)(void *self, struct Moby *owner); } EffectMethod;
typedef struct EffectEndMethod { short offset, pad_02; int (*call)(void *self, struct Moby *owner); } EffectEndMethod;

typedef struct RappelEffectTable {
    EffectMethod slot0, slot1;
    EffectMethod release;               /* 0x10 */
    EffectMethod slot3;
    EffectEndMethod stop;               /* 0x20 */
} RappelEffectTable;

typedef struct RappelEffect {
    int unk_00[2];
    const RappelEffectTable *table;     /* 0x08 */
} RappelEffect;

typedef struct Moby {
    char pad_00[0x58];
    RappelState *state;                 /* 0x58 */
} Moby;

extern void MOBY_StopSound__FUi(unsigned int handle);

static __inline__ void ReleaseEffects(RappelEffect **list, Moby *moby)
{
    while (*list) {
        RappelEffect *e = *list;

        e->table->stop.call((char *)e + e->table->stop.offset, moby);
        e->table->release.call((char *)e + e->table->release.offset, moby);
    }
}

void GadgetBotRappel_Term__FP4Moby(Moby *moby)
{
    RappelState *state = moby->state;

    ReleaseEffects(&state->effects, moby);
    MOBY_StopSound__FUi(state->sound);
}
