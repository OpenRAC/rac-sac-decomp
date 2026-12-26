/* ChangeSubstate__26ExpatGuardState_SuspiciousUi -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the suspicious guard's run to the point it investigates, or stops
 * it there and plays the search animation.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate {
    char pad_00[8];
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
    char pad_10[0xC];
    int field_1C;                   /* 0x1C */
    int field_20;                   /* 0x20 */
    int field_24;                   /* 0x24 */
} Navigate;

typedef struct CurvePoint {
    float x, y, z;
    int wait;                       /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int field_00;
    CurvePoint *points;             /* 0x04 */
    char pad_08[0xC];
    unsigned short pointCount;      /* 0x14 */
} Curve;

struct GuardData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    Navigate *navigate;             /* 0x54 */
    struct GuardData *data;         /* 0x58 */
} Moby;

typedef struct GuardData {
    char pad_00[0x20];
    unsigned int anim;              /* 0x20 */
    Moby *kingpin;                  /* 0x24 */
    char pad_28[0x14];
    Curve *curve;                   /* 0x3C */
    VEC3 curvePos;                  /* 0x40 */
    unsigned char curvePoint;       /* 0x4C */
    char pad_4D[3];
    float offsetX;                  /* 0x50 */
    float offsetZ;                  /* 0x54 */
    char pad_58[0x38];
    float searchX;                  /* 0x90 */
    float searchZ;                  /* 0x94 */
} GuardData;

typedef struct SuspiciousData {
    unsigned int substate;          /* 0x00 */
} SuspiciousData;

typedef struct StateMachine {
    char pad_00[0xC];
    SuspiciousData *stateData;     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState_Suspicious {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGuardState_Suspicious;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void ExpatGuard_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *point);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern int rand(void);

static __inline__ void SetVec4(VEC4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void StopNavigate(Navigate *navigate)
{
    navigate->field_1C = 0;
    navigate->field_24 = 0;
    navigate->field_20 = 0;
    navigate->turnSpeed = 0.0f;
    navigate->turnAngle = 0.0f;
}

void ChangeSubstate__26ExpatGuardState_SuspiciousUi(ExpatGuardState_Suspicious *self, unsigned int substate)
{
    SuspiciousData *state = self->machine->stateData;
    Moby *moby;
    Navigate *navigate;
    GuardData *data;
    VEC4 point;
    float duration;

    if (state->substate == substate)
        return;

    moby = self->machine->moby;
    navigate = moby->navigate;
    data = moby->data;

    state->substate = substate;
    switch (substate) {
    case 5:
        StopNavigate(navigate);
        data->anim = 0x12;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x12, 0.1f, 0, 1, 0.0f);
        break;
    case 4:
        SetVec4(&point, data->searchX, 0.0f, data->searchZ, 1.0f);
        ExpatGuard_SetNavPoint__FP4MobyP4VEC4(moby, &point);
        data->anim = 5;
        duration = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 5);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, data->anim, 0.3f, 0, 1, duration * (rand() * (1.0f / 2147483648.0f)));
        break;
    }
}
