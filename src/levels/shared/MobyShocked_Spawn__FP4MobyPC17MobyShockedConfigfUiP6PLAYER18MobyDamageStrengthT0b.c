/* MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the electric shock effect on an object. When asked to look for a running one first,
 * an effect already on the object only gets its time set again.
 */

struct PLAYER;

typedef struct Moby {
    char pad_00[0x48];
    void *sub;                      /* 0x48 */
} Moby;

typedef struct MobyShockedConfig {
    int duration;                   /* 0x00 */
} MobyShockedConfig;

typedef struct MobyShocked {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const char *vtable;             /* 0x08 */
    char pad_0C[0xBC];
    int timeLeft;                   /* 0xC8 */
    Moby *moby;                     /* 0xCC */
    char pad_D0[0x14];
    struct MobyShocked *next;       /* 0xE4 */
} MobyShocked;

typedef struct ActorChain {
    MobyShocked *used;              /* 0x00 */
    MobyShocked *free;              /* 0x04 */
} ActorChain;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[8];
    ActorChain *records;            /* 0x0C */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;            /* 0x08 */
} ACTOR_Troupe;

extern ACTOR_Troupe D_L01_003B31C8;
extern const char _vt$11MobyShocked[];
extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, ACTOR_Troupe *troupe, int count);
extern void Spawn__11MobyShockedP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthbT1(
    MobyShocked *self, Moby *moby, const MobyShockedConfig *config, float damage, unsigned int flags,
    struct PLAYER *player, int strength, int first, Moby *source);

static __inline__ MobyShocked *Construct(MobyShocked *self)
{
    if (self != 0) {
        self->unk_00 = 0;
        self->unk_04 = 0;
        self->vtable = _vt$11MobyShocked;
        self->timeLeft = 0;
    }
    return self;
}

void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(
    Moby *moby, const MobyShockedConfig *config, float damage, unsigned int flags,
    struct PLAYER *player, int strength, Moby *source, int reuse)
{
    int ok = 0;
    MobyShocked *effect;

    if (moby->sub == 0)
        return;
    if (reuse) {
        ACTOR_Block *block;

        for (block = D_L01_003B31C8.blocks; block != 0; block = block->next) {
            MobyShocked *running;

            for (running = block->records->used; running != 0; running = running->next) {
                if (running->moby == moby) {
                    running->timeLeft = config->duration;
                    return;
                }
            }
        }
    }
    effect = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, &D_L01_003B31C8, 1);
    if (ok) {
        Spawn__11MobyShockedP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthbT1(
            Construct(effect), moby, config, damage, flags, player, strength, 1, source);
    }
}
