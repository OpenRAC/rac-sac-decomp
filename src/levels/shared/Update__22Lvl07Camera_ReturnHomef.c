/* Update__22Lvl07Camera_ReturnHomef -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the camera back to its patrol path, then turns it until it faces the way
 * it did when it left and lets the patrol go on.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
} MATRIX4;

typedef struct Navigate Navigate;
typedef struct NavigateParams NavigateParams;
typedef struct SpringParams SpringParams;

typedef struct StateData {
    float angle;            /* 0x00 */
    float speed;            /* 0x04 */
    int substate;           /* 0x08 */
} StateData;

typedef struct CameraState {
    char pad_00[0x2C];
    MATRIX4 matrix;         /* 0x2C */
    unsigned char away;     /* 0x6C */
} CameraState;

typedef struct Moby {
    MATRIX4 matrix;         /* 0x00 */
    char pad_40[0x14];
    Navigate *params;       /* 0x54 */
    CameraState *state;     /* 0x58 */
} Moby;

typedef struct StateOwner {
    char pad_00[0xC];
    StateData *data;        /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateOwner;

typedef struct State {
    int field_00;
    StateOwner *owner;      /* 0x04 */
} State;

extern float G_yClampDist;
extern const NavigateParams D_L01_002ACC38;
extern const SpringParams D_L01_002ACC44;
extern float D_L01_003B07C8;
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const MATRIX4 *matrix, float radius, float height, unsigned int flags);
extern void Lvl07Camera_UpdateHover__FP4Moby(Moby *moby);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *matrix, float *angle, float *speed, const VEC4 *direction, const SpringParams *spring);

static __inline__ void CopyRow(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void CopyRotation(MATRIX4 *out, const MATRIX4 *in)
{
    CopyRow(&out->forward, &in->forward);
    CopyRow(&out->right, &in->right);
    CopyRow(&out->up, &in->up);
}

static __inline__ float DotXZ(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->z * b->z;
}

void Update__22Lvl07Camera_ReturnHomef(State *self, float dt)
{
    StateData *data = self->owner->data;
    Moby *moby = self->owner->moby;
    Navigate *navigate = moby->params;
    CameraState *state = moby->state;

    switch (data->substate) {
    case 0: {
        int moving = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, &D_L01_002ACC38, 0, G_yClampDist);

        GU_DamageBreakables__FPC7MATRIX4ffUi(&moby->matrix, 0.75f, 0.75f, 0);
        Lvl07Camera_UpdateHover__FP4Moby(moby);
        if (!moving) {
            data->substate = 1;
        }
        break;
    }
    case 1:
        GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&moby->matrix, &data->angle, &data->speed, &state->matrix.forward, &D_L01_002ACC44);
        if (DotXZ(&state->matrix.forward, &moby->matrix.forward) >= D_L01_003B07C8) {
            CopyRotation(&moby->matrix, &state->matrix);
            state->away = 0;
        }
        break;
    }
}
