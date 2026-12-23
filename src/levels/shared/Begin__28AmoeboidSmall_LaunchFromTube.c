/* Begin__28AmoeboidSmall_LaunchFromTube -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the launch from a tube: sets a flag on the enemy's slot in its controller,
 * plays the looping flight animation and resets the speed, the phase and the falling flag.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Update__28AmoeboidSmall_LaunchFromTubef.c.
 */

typedef struct AnimData AnimData;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct EnemySlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemySlot;

typedef struct ControllerMoby {
    char pad_00[0x58];
    EnemySlot *slots;               /* 0x58 */
} ControllerMoby;

typedef struct EnemyState {
    char pad_00[0x20];
    ControllerMoby *controller;     /* 0x20 */
    char pad_24[0x1C];
    int slot;                       /* 0x40 */
} EnemyState;

typedef struct Moby {
    char pad_00[0x58];
    EnemyState *state;              /* 0x58 */
} Moby;

typedef struct LaunchData {
    VEC3 velocity;                  /* 0x00 */
    int phase;                      /* 0x0C */
    float radius;                   /* 0x10 */
    unsigned char falling;          /* 0x14 */
} LaunchData;

typedef struct StateMachine {
    char pad_00[0xC];
    LaunchData *launch;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct AmoeboidSmall_LaunchFromTube {
    void *vtable;
    StateMachine *machine;          /* 0x04 */
} AmoeboidSmall_LaunchFromTube;

extern const AnimData D_L03_002D4598;
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(AmoeboidSmall_LaunchFromTube *self, const AnimData *anim, int restart, int loop, float time);

static __inline__ EnemySlot *GetSlot(const ControllerMoby *controller, int index)
{
    return &controller->slots[index];
}

static __inline__ void SetVector(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void Begin__28AmoeboidSmall_LaunchFromTube(AmoeboidSmall_LaunchFromTube *self)
{
    LaunchData *launch = self->machine->launch;
    Moby *moby = self->machine->moby;

    GetSlot(moby->state->controller, moby->state->slot)->flags |= 4;
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, &D_L03_002D4598, 0, 1, 0.0f);
    SetVector(&launch->velocity, 0.0f, 0.0f, 0.0f);
    launch->phase = 2;
    launch->falling = 0;
}
