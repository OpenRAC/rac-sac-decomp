/* Begin__10ClankDrown -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the drowning: plays its animation, stops the vertical motion, disables the
 * moby and sets a skill point counter that is between 1 and 0x3F to 0x80.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct State {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct CLANK {
    char pad_000[0xB0];
    float verticalSpeed;            /* 0x0B0 */
    char pad_0B4[0x1AC];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    int anim;                       /* 0x3BC */
    char pad_3C0[0x980];
    char armStates[0x14];           /* 0xD40 */
    State state_D54;                /* 0xD54 */
} CLANK;

typedef struct StateMachine {
    char pad_00[0x10];
    CLANK *clank;                   /* 0x10 */
} StateMachine;

typedef struct SkillPointTempData {
    char pad_00[0xD];
    unsigned char unk_0D;           /* 0x0D */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern void SetActiveState__12StateMachineP5State(void *machine, State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void PlayAnim(CLANK *clank, unsigned int anim, float blend)
{
    clank->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(clank->moby, anim, blend, 0, 1, 0.0f);
}

void Begin__10ClankDrown(State *self)
{
    CLANK *clank = self->machine->clank;

    SetActiveState__12StateMachineP5State(clank->armStates, &clank->state_D54);
    PlayAnim(clank, 0xA4, 0.15f);
    clank->verticalSpeed = 0.0f;
    clank->moby->flags |= 8;
    if (g_skillPointTempData.unk_0D >= 1 && g_skillPointTempData.unk_0D < 0x40)
        g_skillPointTempData.unk_0D = 0x80;
}
