/* Begin__14TangleVineTrap -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the trapped animation, marks the trap as not yet closed and remembers
 * the draw flags of the caught moby.
 */

typedef struct Moby {
    char pad_00[0x74];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct TrapOwner {
    int active;                     /* 0x00 */
    struct Moby *trap;              /* 0x04 */
    int drawFlags;                  /* 0x08 */
} TrapOwner;

typedef struct StateMachine {
    char pad_00[0xC];
    TrapOwner *owner;               /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct TangleVineTrapConfig {
    unsigned int anim;              /* 0x00 */
} TangleVineTrapConfig;

typedef struct TangleVineTrap {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    const TangleVineTrapConfig *config; /* 0x0C */
} TangleVineTrap;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int hold, int loop, float start);

void Begin__14TangleVineTrap(TangleVineTrap *self)
{
    Moby *moby = self->machine->moby;
    TrapOwner *owner;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    owner = self->machine->owner;
    owner->active = 0;
    owner->drawFlags = moby->drawFlags;
}
