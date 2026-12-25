/* Update__14HBA_GoToTargetf -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steers the henchbot to its target, when it has one, and runs the shared
 * go-to-target update. The result of setting the target is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;
typedef struct Navigate Navigate;

typedef struct BotVars {
    char pad_000[0x11C];
    Moby *target;               /* 0x11C */
} BotVars;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x54 - 0x3C];
    Navigate *navigate;         /* 0x54 */
    BotVars *vars;              /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct HBA_GoToTarget {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
} HBA_GoToTarget;

extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern void Update__18HenchbotGoToTargetf(HBA_GoToTarget *self, float dt);

void Update__14HBA_GoToTargetf(HBA_GoToTarget *self, float dt)
{
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;
    Moby *target = moby->vars->target;

    if (target != 0) {
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &target->pos, 1);
        Update__18HenchbotGoToTargetf(self, dt);
    }
}
