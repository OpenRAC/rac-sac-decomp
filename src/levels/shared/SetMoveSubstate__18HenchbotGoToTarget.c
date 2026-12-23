/* SetMoveSubstate__18HenchbotGoToTarget -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses between walking and running by the distance to the point the enemy
 * navigates to.
 */

typedef struct VEC2 {
    float x;                            /* 0x00 */
    float y;                            /* 0x04 */
} VEC2;

typedef struct Navigate {
    VEC2 target;                        /* 0x00 */
} Navigate;

typedef struct GoToTargetConfig {
    char pad_00[0xC];
    float walkDistanceSq;               /* 0x0C */
} GoToTargetConfig;

typedef struct Moby {
    char pad_00[0x30];
    float posX;                         /* 0x30 */
    float posY;                         /* 0x34 */
    float posZ;                         /* 0x38 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct HenchbotGoToTarget {
    int unk_00;                         /* 0x00 */
    StateMachine *machine;              /* 0x04 */
    char pad_08[0x8];
    Navigate *navigate;                 /* 0x10 */
    char pad_14[0x14];
    const GoToTargetConfig *config;     /* 0x28 */
} HenchbotGoToTarget;

extern void SwitchSubstate__18HenchbotGoToTarget26HenchbotGoToTargetSubstate(HenchbotGoToTarget *self, int substate);

static __inline__ void GetTarget(const Navigate *navigate, VEC2 *out)
{
    out->x = navigate->target.x;
    out->y = navigate->target.y;
}

void SetMoveSubstate__18HenchbotGoToTarget(HenchbotGoToTarget *self)
{
    Moby *moby = self->machine->moby;
    VEC2 target;
    float dx;
    float dz;

    GetTarget(self->navigate, &target);
    dx = target.x - moby->posX;
    dz = target.y - moby->posZ;
    if (dx * dx + dz * dz < self->config->walkDistanceSq) {
        SwitchSubstate__18HenchbotGoToTarget26HenchbotGoToTargetSubstate(self, 2);
    } else {
        SwitchSubstate__18HenchbotGoToTarget26HenchbotGoToTargetSubstate(self, 1);
    }
}
