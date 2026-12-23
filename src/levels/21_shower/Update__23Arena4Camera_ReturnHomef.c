/* Update__23Arena4Camera_ReturnHomef -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flies the camera back to its home point, then turns it towards the home
 * heading. Once it faces that way its axes are set to the home ones and the
 * return request is cleared.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    char pad_00[0x14];
    VEC4 homeRight;
    VEC4 homeForward;
    VEC4 homeUp;
    char pad_44[0x10];
    unsigned char returnHome;
} CameraState;

typedef struct {
    VEC4 row[4];
    char pad_40[0x14];
    void *navigate;
    CameraState *state;
} Moby;

typedef struct {
    float angle;
    float speed;
    int step;
} ReturnHomeData;

typedef struct {
    char pad_00[0xC];
    ReturnHomeData *data;
    Moby *moby;
} StateMachine;

typedef struct {
    int field_00;
    StateMachine *machine;
} ReturnHome;

extern float G_yClampDist;
extern char D_L21_002CC0B8[];
extern char D_L21_002CC0C4[];
extern float D_L21_003CCD50;

extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(void *navigate, Moby *moby, const void *params, unsigned int flags, float yClamp);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern void Arena4Camera_UpdateHover__FP4Moby(Moby *moby);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *moby, float *angle, float *speed, const VEC4 *heading, const void *spring);

static __inline__ float dotXZ(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void copyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Update__23Arena4Camera_ReturnHomef(ReturnHome *self, float dt)
{
    ReturnHomeData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    void *navigate = moby->navigate;
    CameraState *state = moby->state;
    int arrived;

    switch (data->step) {
    case 0:
        arrived = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, D_L21_002CC0B8, 0, G_yClampDist);
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.75f, 0.75f, 0);
        Arena4Camera_UpdateHover__FP4Moby(moby);
        if (arrived == 0) {
            data->step = 1;
        }
        break;
    case 1:
        GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &data->angle, &data->speed, &state->homeUp, D_L21_002CC0C4);
        if (dotXZ(&state->homeUp, &moby->row[2]) >= D_L21_003CCD50) {
            copyVec4(&moby->row[2], &state->homeUp);
            copyVec4(&moby->row[0], &state->homeRight);
            copyVec4(&moby->row[1], &state->homeForward);
            state->returnHome = 0;
        }
        break;
    }
}
