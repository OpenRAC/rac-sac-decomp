/* ChangeSubstate__11Expat_SnipeUi -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the substate of the sniping: starts the aiming, firing or recovery
 * animation of a burst of shots.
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

typedef struct ExpatData {
    char pad_00[0x50];
    int anim;                       /* 0x50 */
    char pad_54[0x14];
    VEC2 strafeDir;                 /* 0x68 */
    char pad_70[4];
    int fired;                      /* 0x74 */
    char pad_78[0x38];
    QUAT aim;                       /* 0xB0 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[8];
    Navigate *navigate;             /* 0x54 */
    ExpatData *data;                /* 0x58 */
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

typedef struct Expat_Snipe {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    unsigned int shots;             /* 0x0C */
    char pad_10[4];
    unsigned int substate;          /* 0x14 */
} Expat_Snipe;

extern const VEC3 G_UpVector;
extern const QUAT D_L29_003BF058;

extern float sqrtf(float x);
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

void ChangeSubstate__11Expat_SnipeUi(Expat_Snipe *self, unsigned int substate)
{
    Moby *moby = self->machine->moby;
    ExpatData *data = moby->data;

    self->substate = substate;
    switch (substate) {
    case 3: {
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
    case 4:
        data->anim = 0xC;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xC, 0.1f, 0, 1, 0.0f);
        data->fired = 0;
        break;
    case 5:
        data->anim = 0xD;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xD, 0.1f, 0, 1, 0.0f);
        data->aim = D_L29_003BF058;
        break;
    }
}
