/* MobyShocked_SpawnNoSparks__FP4MobyPC17MobyShockedConfigb -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shocks a moby without sparks or damage: takes a new effect from the troupe and
 * starts it.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Moby;

struct ACTOR_Troupe;
struct PLAYER;
struct MobyShockedConfig;

typedef struct MobyShocked {
    void *previous;                 /* 0x00 */
    void *next;                     /* 0x04 */
    const void *vtable;             /* 0x08 */
    char pad_0C[0xC8 - 0x0C];
    int active;                     /* 0xC8 */
} MobyShocked;

extern const char _vt$11MobyShocked[];
extern struct ACTOR_Troupe D_L01_003B31C8;

extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, struct ACTOR_Troupe *troupe, int wanted);
extern void Spawn__11MobyShockedP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthbT1(
    MobyShocked *self, Moby *moby, const struct MobyShockedConfig *config, float damage,
    unsigned int gadget, struct PLAYER *player, int strength, int sparks, Moby *source);

static __inline__ MobyShocked *Construct(MobyShocked *self)
{
    if (self != 0) {
        self->previous = 0;
        self->next = 0;
        self->vtable = _vt$11MobyShocked;
        self->active = 0;
    }
    return self;
}

void MobyShocked_SpawnNoSparks__FP4MobyPC17MobyShockedConfigb(Moby *moby,
    const struct MobyShockedConfig *config, int unused)
{
    int count = 0;
    void *memory = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, &D_L01_003B31C8, 1);

    if (count != 0) {
        Spawn__11MobyShockedP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthbT1(
            Construct(memory), moby, config, 0.0f, 0, 0, 0, 0, 0);
    }
}
