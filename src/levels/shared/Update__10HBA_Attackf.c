/* Update__10HBA_Attackf -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the id of the target up to date while there is one, then runs the basic
 * melee update.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct HenchbotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    struct HenchbotState *state; /* 0x58 */
} Moby;

typedef struct HenchbotState {
    char pad_00[0x11C];
    Moby *target;               /* 0x11C */
} HenchbotState;

typedef struct AttackData {
    char pad_00[8];
    int targetId;               /* 0x08 */
} AttackData;

typedef struct StateContext {
    char pad_00[0xC];
    AttackData *data;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct HBA_Attack {
    int unk_00;
    StateContext *context;      /* 0x04 */
} HBA_Attack;

extern int GadgetBot_GetTargetId__FP4Moby(Moby *moby);
extern void Update__10BasicMeleef(HBA_Attack *self, float dt);

void Update__10HBA_Attackf(HBA_Attack *self, float dt)
{
    Moby *target = self->context->moby->state->target;

    if (target)
        self->context->data->targetId = GadgetBot_GetTargetId__FP4Moby(target);
    Update__10BasicMeleef(self, dt);
}
