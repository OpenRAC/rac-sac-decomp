/* Update__22StaticMidge_ReturnHomef -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the midge back to its home position while it watches for the player,
 * then turns it to its home orientation and ends the return.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;


typedef struct SpringParams {
    float unk_00[4];
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turn;          /* 0x0C */
} NavigateParams;

typedef struct MidgeParams {
    char pad_00[0x34];
    void *target;               /* 0x34 */
    char pad_38[0xB];
    unsigned char lowAlert;     /* 0x43 */
} MidgeParams;

typedef struct MidgeState {
    char pad_00[0x20];
    char alert[0x34];           /* 0x20 */
    unsigned char noDetection;  /* 0x54 */
    char pad_55[0x35B];
    VEC4 homeRight;             /* 0x3B0 */
    VEC4 homeForward;           /* 0x3C0 */
    VEC4 homeUp;                /* 0x3D0 */
    char pad_3E0[0x10];
    unsigned char awayFromHome; /* 0x3F0 */
} MidgeState;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    MidgeParams *params;        /* 0x54 */
    MidgeState *state;          /* 0x58 */
} Moby;

typedef struct ReturnHomeData {
    float angle;                /* 0x00 */
    float velocity;             /* 0x04 */
    unsigned int substate;      /* 0x08 */
} ReturnHomeData;

typedef struct StateContext {
    char pad_00[0xC];
    ReturnHomeData *data;       /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct ReturnHomeParams {
    char pad_00[8];
    const NavigateParams *navigate; /* 0x08 */
} ReturnHomeParams;

typedef struct StaticMidge_ReturnHome {
    int unk_00;
    StateContext *context;      /* 0x04 */
    int unk_08;
    ReturnHomeParams *params;   /* 0x0C */
} StaticMidge_ReturnHome;

extern char D_L19_002BC4E8[];   /* alert configuration */
extern float D_L19_003BF3B8;    /* cosine of the angle that counts as aligned */
extern float G_yClampDist;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(void *moby, void *moby2, const void *config, void *data, const void *matrix, unsigned int level);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(void *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern void StaticMidge_Moved__FP4Moby(Moby *moby);
extern void ChangeSubstate__22StaticMidge_ReturnHomeUi(StaticMidge_ReturnHome *self, unsigned int substate);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(void *matrix, float *angle, float *velocity, const VEC4 *target, const SpringParams *spring);

static __inline__ float DotXZ(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void CopyRow(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Update__22StaticMidge_ReturnHomef(StaticMidge_ReturnHome *self, float dt)
{
    StateContext *context = self->context;
    Moby *moby = context->moby;
    ReturnHomeData *data = context->data;
    MidgeState *state = moby->state;
    MidgeParams *params = moby->params;

    MOBY_GetMobyAnimTime__FPC4Moby(moby);
    if (!state->noDetection) {
        unsigned int level = params->lowAlert ? 2 : 1;

        Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
            params->target, moby, D_L19_002BC4E8, state->alert, moby, level);
    }

    switch (data->substate) {
    case 0: {
        int moving = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(params, moby, self->params->navigate, 0, G_yClampDist);

        StaticMidge_Moved__FP4Moby(moby);
        if (!moving) {
            ChangeSubstate__22StaticMidge_ReturnHomeUi(self, 1);
        } else {
            GU_DamageBreakables__FPC4VEC3fUi(&moby->pos, 0.5f, 0);
            GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
        }
        break;
    }
    case 1:
        GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &data->angle, &data->velocity, &state->homeUp, &self->params->navigate->turn);
        if (DotXZ(&state->homeUp, &moby->up) >= D_L19_003BF3B8) {
            CopyRow(&moby->up, &state->homeUp);
            CopyRow(&moby->right, &state->homeRight);
            CopyRow(&moby->forward, &state->homeForward);
            state->awayFromHome = 0;
        }
        break;
    }
}
