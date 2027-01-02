/* ChangeSubstate__25HenchbotCarnival_JumpDownUi -- 344 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Enters a step of the jump down: a random wait, the take-off, the fall, or the
 * landing, which puts the henchbot back on the floor.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
    char pad_40[0x14];
    void *params;           /* 0x54 */
    void *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;     /* 0x64 */
} Moby;

typedef struct JumpDownData {
    float delay;            /* 0x00 */
    unsigned int substate;  /* 0x04 */
    VEC3 start;             /* 0x08 */
    VEC3 end;               /* 0x14 */
    VEC3 control;           /* 0x20 */
    float t;                /* 0x2C */
} JumpDownData;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpDownData *data;     /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct HenchbotCarnival_JumpDown {
    int unk_00;
    StateMachine *machine;  /* 0x04 */
} HenchbotCarnival_JumpDown;

typedef struct ChargeRunNavParams {
    char pad_00[0x2C];
    float height;           /* 0x2C */
} ChargeRunNavParams;

extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern ChargeRunNavParams *HenchbotShared_GetChargeRunNavParams__Fv(void);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

void ChangeSubstate__25HenchbotCarnival_JumpDownUi(HenchbotCarnival_JumpDown *self, unsigned int substate)
{
    JumpDownData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    ChargeRunNavParams *params;

    data->substate = substate;
    switch (substate) {
    case 0:
        data->delay = RandomInt(25);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 1:
        moby->flags |= 0x1000000;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.1f, 0, 1, 0.0f);
        break;
    case 2:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.1f, 0, 1, 0.0f);
        break;
    case 3:
        moby->flags &= ~0x1000000;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.1f, 0, 1, 0.0f);
        params = HenchbotShared_GetChargeRunNavParams__Fv();
        GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, params->height, 0, 1);
        break;
    }
}
