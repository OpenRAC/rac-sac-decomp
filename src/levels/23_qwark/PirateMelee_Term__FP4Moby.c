/* PirateMelee_Term__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts down a melee pirate: ends its state machine, stops and releases its
 * effects, takes it out of the world grid and the enemy controller and keeps it
 * from respawning after a checkpoint. The result of each effect's stop call is dropped.
 */

struct Moby;

typedef struct EffectMethod {
    short offset;
    short pad_02;
    void (*call)(void *self, struct Moby *owner);
} EffectMethod;

typedef struct EffectStopMethod {
    short offset;
    short pad_02;
    int (*call)(void *self, struct Moby *owner);
} EffectStopMethod;

typedef struct EffectTable {
    EffectMethod slot0;
    EffectMethod slot1;
    EffectMethod release;               /* 0x10 */
    EffectMethod slot3;
    EffectStopMethod stop;              /* 0x20 */
} EffectTable;

typedef struct Effect {
    char pad_00[8];
    const EffectTable *table;           /* 0x08 */
} Effect;

typedef struct EffectCallbackManager {
    Effect *first;
} EffectCallbackManager;

typedef struct StateMachine {
    char pad_00[0x114 - 0x3C];
} StateMachine;

typedef struct PirateContent {
    char pad_00[0x3C];
    StateMachine machine;               /* 0x3C */
    EffectCallbackManager effects;      /* 0x114 */
} PirateContent;

typedef struct Moby {
    char pad_00[0x58];
    PirateContent *content;             /* 0x58 */
} Moby;

extern void Terminate__12StateMachine(StateMachine *machine);
extern void PirateShared_TerminateMoby__FP4Moby(Moby *self);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

static __inline__ void ReleaseEffects(EffectCallbackManager *effects, Moby *moby)
{
    while (effects->first) {
        Effect *effect = effects->first;

        effect->table->stop.call((char *)effect + effect->table->stop.offset, moby);
        effect->table->release.call((char *)effect + effect->table->release.offset, moby);
    }
}

void PirateMelee_Term__FP4Moby(Moby *self)
{
    PirateContent *content = self->content;

    Terminate__12StateMachine(&content->machine);
    ReleaseEffects(&content->effects, self);
    PirateShared_TerminateMoby__FP4Moby(self);
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
}
