/* Begin__24BoltThief_FallIntoCombat -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the fall into combat. A thief that falls into combat is reset, put
 * back at its first position raised by the fall height and given its delay; any
 * other one is hidden and waits.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct BoltThiefParams {
    char pad_00[0x50];
    float fallDelay;            /* 0x50 */
    char pad_54[0x1C];
    float fallHeight;           /* 0x70 */
    char pad_74[0x8];
    unsigned char fallsIntoCombat; /* 0x7C */
} BoltThiefParams;

typedef struct Suspicion {
    float unk_00;
    float unk_04;
    VEC2 point;                 /* 0x08 */
    int unk_10;
} Suspicion;

typedef struct BoltThiefState {
    char pad_00[0x44];
    Suspicion suspicion;        /* 0x44 */
    char pad_58[0x20];
    MATRIX4 home;               /* 0x78 */
    int unk_B8;                 /* 0xB8 */
    int unk_BC;
    int unk_C0;                 /* 0xC0 */
} BoltThiefState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x14];
    BoltThiefParams *params;    /* 0x54 */
    BoltThiefState *state;      /* 0x58 */
    char pad_5C[0x8];
    int flags;                  /* 0x64 */
} Moby;

typedef struct FallData {
    float unk_00;
    float delay;                /* 0x04 */
    unsigned char phase;        /* 0x08 */
    unsigned char unk_09;
} FallData;

typedef struct StateMachine {
    char pad_00[0xC];
    FallData *data;                /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_FallIntoCombat {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} BoltThief_FallIntoCombat;

extern VEC3 g_zeroVec3;

extern void BoltThief_Destroy__FP4MobybT1(Moby *moby, int a, int b);

static __inline__ void CopyGroundVector(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void ResetSuspicion(Suspicion *s, const VEC3 *point)
{
    s->unk_10 = 0;
    CopyGroundVector(&s->point, point);
    s->unk_00 = 0.0f;
    s->unk_04 = 0.0f;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->m[2][0] = in->m[2][0];
    out->m[2][1] = in->m[2][1];
    out->m[2][2] = in->m[2][2];
    out->m[2][3] = in->m[2][3];
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = in->m[0][1];
    out->m[0][2] = in->m[0][2];
    out->m[0][3] = in->m[0][3];
    out->m[1][0] = in->m[1][0];
    out->m[1][1] = in->m[1][1];
    out->m[1][2] = in->m[1][2];
    out->m[1][3] = in->m[1][3];
    out->m[3][0] = in->m[3][0];
    out->m[3][1] = in->m[3][1];
    out->m[3][2] = in->m[3][2];
    out->m[3][3] = in->m[3][3];
}

void Begin__24BoltThief_FallIntoCombat(BoltThief_FallIntoCombat *self)
{
    Moby *moby = self->machine->moby;
    FallData *data = self->machine->data;
    BoltThiefParams *params = moby->params;

    moby->flags |= 0x420;
    data->unk_09 = 0;
    data->unk_00 = 0.0f;
    if (params->fallsIntoCombat) {
        BoltThiefState *state = moby->state;

        state->unk_B8 = 0;
        state->unk_C0 = 0;
        ResetSuspicion(&state->suspicion, &g_zeroVec3);
        BoltThief_Destroy__FP4MobybT1(moby, 1, 1);
        moby->flags &= ~0x10;
        CopyMatrix(&moby->matrix, &state->home);
        moby->matrix.m[3][1] += params->fallHeight;
        data->delay = params->fallDelay;
        data->phase = 0;
    } else {
        data->delay = 0.0f;
        moby->flags |= 0x10;
        data->phase = 1;
    }
}
