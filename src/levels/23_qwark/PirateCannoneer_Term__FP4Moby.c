/* PirateCannoneer_Term__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs both termination hooks of every child still in the list, then keeps
 * the moby from respawning after the checkpoint.
 */
typedef struct Moby Moby;

extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

typedef struct {
    short offset;
    short pad02;
    void (*call)(void *self, Moby *moby);
} EffectMethod;

typedef struct {
    short offset;
    short pad02;
    int (*call)(void *self, Moby *moby);
} EffectStopMethod;

typedef struct {
    char pad00[0x10];
    EffectMethod release;       /* 0x10 */
    char pad18[0x20 - 0x18];
    EffectStopMethod stop;      /* 0x20 */
} EffectTable;

typedef struct {
    char pad00[8];
    EffectTable *table;         /* 0x08 */
} Effect;

typedef struct {
    char pad00[0x28];
    Effect *effects;            /* 0x28 */
} CannoneerVars;

struct Moby {
    char pad00[0x58];
    CannoneerVars *vars;         /* 0x58 */
};

static __inline__ void ReleaseEffects(Effect **list, Moby *moby)
{
    while (*list) {
        Effect *e = *list;

        e->table->stop.call((char *)e + e->table->stop.offset, moby);
        e->table->release.call((char *)e + e->table->release.offset, moby);
    }
}

void PirateCannoneer_Term__FP4Moby(Moby *moby)
{
    CannoneerVars *vars = moby->vars;

    ReleaseEffects(&vars->effects, moby);
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(moby);
}
