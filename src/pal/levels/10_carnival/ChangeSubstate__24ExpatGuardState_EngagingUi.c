/* ChangeSubstate__24ExpatGuardState_EngagingUi -- 908 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Changes the substate of the fight: picks the side to strafe to, or starts the
 * aiming, firing or recovery animation of a burst of shots.
 * As in the original code, substates 6 and 7 test the substate again inside
 * their own cases, so the bodies of these tests never run.
 * The y component of the sideways direction is also stored and never read.
 * Adapted from rac-sac-decomp src/levels/29_base/ChangeSubstate__19ExpatState_EngagingUi.c.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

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

typedef struct GuardData {
    char pad_00[0x20];
    int anim;                       /* 0x20 */
    char pad_24[0x34];
    VEC2 strafeDir;                 /* 0x58 */
    char pad_60[0x3C];
    int fired;                      /* 0x9C */
    char pad_A0[0x38];
    QUAT aimTarget;                 /* 0xD8 */
} GuardData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[8];
    Navigate *navigate;             /* 0x54 */
    GuardData *data;                /* 0x58 */
} Moby;

typedef struct AimData {
    VEC3 pos;                       /* 0x00 */
    VEC2 step;                      /* 0x0C */
} AimData;

typedef struct StateMachine {
    char pad_00[0xC];
    AimData *data;                  /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct FireShoulderInfo {
    char pad_00[0x54];
    float spread;                   /* 0x54 */
} FireShoulderInfo;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct ExpatGuardState_Engaging {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    unsigned int shots;             /* 0x0C */
    unsigned char strafeDelay;      /* 0x10 */
    unsigned char fireDelay;        /* 0x11 */
    unsigned char strafeRight;      /* 0x12 */
    char pad_13[0x11];
    unsigned int substate;          /* 0x24 */
} ExpatGuardState_Engaging;

extern const VEC3 G_UpVector;
extern const QUAT D_L10_003ACD48;

extern float sqrtf(float x);
extern const FireShoulderInfo *ExpatShared_GetFireShoulderInfo__Fv(void);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int restart, int loop, float start);
extern int rand(void);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern const MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);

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

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ int RandomRange(int min, int max)
{
    return rand() % (max - min) + min;
}

void ChangeSubstate__24ExpatGuardState_EngagingUi(ExpatGuardState_Engaging *self, unsigned int substate)
{
    Moby *moby = self->machine->moby;
    GuardData *data = moby->data;
    unsigned int previous = self->substate;

    self->substate = substate;
    if (previous == 11)
        self->fireDelay = RandomRange(6, 18) * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
    switch (self->substate) {
    case 7:
        if (self->substate != 7) {
            const MATRIX4 *camera = CAMDRIVER_GetWorldMatrix__Fv();
            VEC2 offset;

            offset.x = moby->pos.x - camera->m[3][0];
            offset.y = moby->pos.z - camera->m[3][2];
            self->strafeRight = offset.x * camera->m[0][0] + offset.y * camera->m[0][2] < 0.0f;
            if (Random() <= 0.25f)
                self->strafeRight ^= 1;
        }
        break;
    case 6:
        if (self->substate != 6)
            self->strafeDelay = 75;
        break;
    case 9: {
        AimData *target = self->machine->data;
        VEC2 *step = &target->step;
        VEC3 dir;
        VEC3 side;

        StopNavigate(moby->navigate);
        data->strafeDir.x = 0.0f;
        data->strafeDir.y = 0.0f;
        self->shots = 0;
        data->anim = 0xB;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xB, 0.1f, 0, 1, 0.0f);
        moby->anim->speed = 2.0f;
        ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target->pos);
        Subtract(&dir, &target->pos, &moby->pos);
        Cross(&side, &dir, &G_UpVector);
        SetLength2D(step, &side, ExpatShared_GetFireShoulderInfo__Fv()->spread);
        target->pos.x -= step->x;
        target->pos.z -= step->y;
        break;
    }
    case 10:
        data->anim = 0xC;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xC, 0.1f, 0, 1, 0.0f);
        data->fired = 0;
        break;
    case 11:
        data->anim = 0xD;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xD, 0.1f, 0, 1, 0.0f);
        data->aimTarget = D_L10_003ACD48;
        break;
    }
}
