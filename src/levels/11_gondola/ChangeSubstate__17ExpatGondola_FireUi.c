/* ChangeSubstate__17ExpatGondola_FireUi -- 648 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the substate of the firing: starts the aiming, firing or recovery animation of
 * a burst of shots. The height of the side vector is stored and never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct Navigate {
    char pad_00[8];
    float unk_08;
    float unk_0C;
    char pad_10[0xC];
    float unk_1C;
    float unk_20;
    float unk_24;
} Navigate;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct ExpatData {
    char pad_00[0x58];
    Navigate navigate;              /* 0x58 */
    char pad_80[0x5C];
    QUAT aim;                       /* 0xDC */
} ExpatData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct FireData {
    VEC3 target;                    /* 0x00 */
    VEC2 step;                      /* 0x0C */
    unsigned char bursts;           /* 0x14 */
    unsigned int substate;          /* 0x18 */
    int laser;                      /* 0x1C */
} FireData;

typedef struct StateMachine {
    char pad_00[0xC];
    FireData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct FireShoulderInfo {
    char pad_00[0x54];
    float spread;                   /* 0x54 */
} FireShoulderInfo;

typedef struct ExpatGondola_Fire {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGondola_Fire;

extern const VEC3 G_UpVector;
extern const QUAT D_L11_003C4130;

extern float sqrtf(float x);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern const FireShoulderInfo *ExpatShared_GetFireShoulderInfo__Fv(void);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int restart, int loop, float start);

static __inline__ void StopNavigate(Navigate *navigate)
{
    navigate->unk_1C = 0.0f;
    navigate->unk_24 = 0.0f;
    navigate->unk_20 = 0.0f;
    navigate->unk_08 = 0.0f;
    navigate->unk_0C = 0.0f;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLength2D(VEC2 *out, const VEC3 *v, float length)
{
    float scale = length / sqrtf(v->x * v->x + v->z * v->z);

    out->x = scale * v->x;
    out->y = scale * v->z;
}

void ChangeSubstate__17ExpatGondola_FireUi(ExpatGondola_Fire *self, unsigned int substate)
{
    Moby *moby = self->machine->moby;
    FireData *fire = self->machine->data;
    ExpatData *data = moby->data;

    switch (substate) {
    case 0: {
        VEC2 *step = &fire->step;
        VEC3 dir;
        VEC3 side;

        StopNavigate(&data->navigate);
        fire->bursts = 0;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xB, 0.12f, 0, 1, 0.0f);
        moby->anim->speed = 2.0f;
        ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &fire->target);
        Subtract(&dir, &fire->target, &moby->pos);
        Cross(&side, &dir, &G_UpVector);
        SetLength2D(step, &side, ExpatShared_GetFireShoulderInfo__Fv()->spread);
        fire->target.x -= step->x;
        fire->target.z -= step->y;
        break;
    }
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xC, 0.12f, 0, 1, 0.0f);
        moby->anim->speed = MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 1.5f;
        data->aim = D_L11_003C4130;
        fire->laser = 0;
        break;
    case 2:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xD, 0.12f, 0, 1, 0.0f);
        data->aim = D_L11_003C4130;
        break;
    }
    fire->substate = substate;
}
