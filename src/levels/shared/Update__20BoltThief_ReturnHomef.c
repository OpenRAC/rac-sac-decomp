/* Update__20BoltThief_ReturnHomef -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the thief back to its home position, then turns it to its first facing and
 * ends the return.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

struct Navigate;
struct NavigateParams;
struct SpringParams;

typedef struct BoltThiefState {
    char pad_00[0x78];
    VEC4 homeRight;                 /* 0x78 */
    VEC4 homeUp;                    /* 0x88 */
    VEC4 homeForward;               /* 0x98 */
    char pad_A8[0x20];
    unsigned char returning;        /* 0xC8 */
} BoltThiefState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    struct Navigate *navigate;      /* 0x54 */
    BoltThiefState *state;          /* 0x58 */
} Moby;

typedef struct ReturnHomeData {
    float turnSpeed;                /* 0x00 */
    float turnAngle;                /* 0x04 */
    int substate;                   /* 0x08 */
} ReturnHomeData;

typedef struct StateMachine {
    char pad_00[0xC];
    ReturnHomeData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct BoltThief_ReturnHome {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} BoltThief_ReturnHome;

extern float G_yClampDist;
extern const char D_L16_002B77D0[];
extern const char D_L16_002B77DC[];
extern float D_L16_003B9074;
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(struct Navigate *navigate, Moby *moby, const struct NavigateParams *params, unsigned int flags, float yClamp);
extern void BoltThief_Moved__FP4Moby(Moby *moby);
extern void ChangeSubstate__20BoltThief_ReturnHomeUi(BoltThief_ReturnHome *self, unsigned int substate);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC4 *pos, float radius, unsigned int flags);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC4 *direction, const struct SpringParams *spring);

static __inline__ void CopyRow(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ float DotXZ(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->z * b->z;
}

void Update__20BoltThief_ReturnHomef(BoltThief_ReturnHome *self, float dt)
{
    ReturnHomeData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    struct Navigate *navigate = moby->navigate;
    BoltThiefState *state = moby->state;

    switch (data->substate) {
    case 0: {
        int walking = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(
            navigate, moby, (const struct NavigateParams *)D_L16_002B77D0, 0, G_yClampDist);

        BoltThief_Moved__FP4Moby(moby);
        GU_DamageBreakables__FPC4VEC3fUi(&moby->matrix.row[3], 0.75f, 0);
        GU_ClampToFloor__FP4VEC3fPfb(&moby->matrix.row[3], 0.2f, 0, 1);
        if (!walking)
            ChangeSubstate__20BoltThief_ReturnHomeUi(self, 1);
        break;
    }
    case 1:
        GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&moby->matrix, &data->turnSpeed, &data->turnAngle, &state->homeForward,
                                                                   (const struct SpringParams *)D_L16_002B77DC);
        BoltThief_Moved__FP4Moby(moby);
        if (DotXZ(&state->homeForward, &moby->matrix.row[2]) >= D_L16_003B9074) {
            CopyRow(&moby->matrix.row[2], &state->homeForward);
            CopyRow(&moby->matrix.row[0], &state->homeRight);
            CopyRow(&moby->matrix.row[1], &state->homeUp);
            state->returning = 0;
        }
        break;
    }
}
