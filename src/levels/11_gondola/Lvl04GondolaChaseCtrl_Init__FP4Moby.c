/* Lvl04GondolaChaseCtrl_Init__FP4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the chase, takes the wind direction from the lead gondola and starts
 * watching the skill point if it is still open.
 *
 * The retail code itself stores the negated y of the direction and then replaces
 * it with -0.2 before any read.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    VEC4 right;           /* 0x00 */
    VEC4 forward;         /* 0x10 */
    VEC4 up;              /* 0x20 */
    VEC3 pos;             /* 0x30 */
    float pos_w;          /* 0x3C */
    void *type;           /* 0x40 */
    unsigned char form;   /* 0x44 */
    unsigned char mode;   /* 0x45 */
    char pad_46[0xE];
    void *params;         /* 0x54 */
    void *state;          /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;   /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct {
    char pad_00[0x25];
    unsigned char unk_25;     /* 0x25 */
} LinkedParams;

typedef struct {
    Moby *first;              /* 0x00 */
} GroupParams;

typedef struct {
    char pad_00[0xC];
    Moby *group;              /* 0x0C */
    char pad_10[0x40];
    Moby *unk_50;             /* 0x50 */
} ChaseCtrlParams;

typedef struct {
    int unk_00;
    int unk_04;
    unsigned char unk_08;
    int unk_0C;
    VEC3 direction;           /* 0x10 */
} ChaseCtrlState;

typedef struct {
    char pad_00[0x8];
    unsigned char failed;     /* 0x08 */
    char pad_09[0x3];
    unsigned char active;     /* 0x0C */
} SkillPointTempData;

extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern SkillPointTempData g_skillPointTempData;

static __inline__ void NegateVec3(VEC3 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

int Lvl04GondolaChaseCtrl_Init__FP4Moby(Moby *self)
{
    ChaseCtrlState *state = (ChaseCtrlState *)self->state;
    ChaseCtrlParams *params = (ChaseCtrlParams *)self->params;

    state->unk_00 = 0;
    state->unk_04 = 0;
    state->unk_08 = 0;
    state->unk_0C = 0;
    ((LinkedParams *)params->unk_50->params)->unk_25 = 0;
    NegateVec3(&state->direction, &((GroupParams *)params->group->params)->first->up);
    state->direction.y = -0.2f;
    if (!GLOBAL_GetFlagBit__FUiUc(26, 6)) {
        g_skillPointTempData.active = 1;
        g_skillPointTempData.failed = 0;
    }
    return 1;
}
