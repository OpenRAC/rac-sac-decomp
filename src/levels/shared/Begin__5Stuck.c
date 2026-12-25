/* Begin__5Stuck -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers where the target can be reached and starts the waiting animation.
 * The result of Navigate_MakeValidPos and the flag it writes are not used.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct StateMachine {
    char pad_00[0x4];
    struct Stuck *activeState;          /* 0x04 */
    char pad_08[0x4];
    VEC2 *memory;                       /* 0x0C */
    struct Moby *moby;                  /* 0x10 */
} StateMachine;

typedef struct StuckConfig {
    unsigned int anim;                  /* 0x00 */
    float distance;                     /* 0x04 */
} StuckConfig;

typedef struct Stuck {
    int field_00;                       /* 0x00 */
    StateMachine *machine;              /* 0x04 */
    int field_08;                       /* 0x08 */
    struct Navigate *navigate;          /* 0x0C */
    const StuckConfig *config;          /* 0x10 */
} Stuck;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, void *pos);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const struct Navigate *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int flag_a, int flag_b, float start);

void Begin__5Stuck(Stuck *self)
{
    VEC2 *memory = self->machine->memory;
    VEC4 target;
    unsigned char moved;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    target.w = 1.0f;
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self->navigate, &target, &moved, 1);
    memory->x = target.x;
    memory->y = target.z;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, self->config->anim, 0.125f, 0, 1, 0.0f);
}
