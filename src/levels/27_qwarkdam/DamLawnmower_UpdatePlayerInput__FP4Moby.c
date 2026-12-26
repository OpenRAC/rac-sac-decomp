/* DamLawnmower_UpdatePlayerInput__FP4Moby -- 656 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steers the lawnmower from the second pad. The analog stick, or the direction buttons when it
 * is at rest, gives a direction relative to the camera, which becomes the wanted heading; the
 * lawnmower then turns towards that heading.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct DamLawnmowerState {
    VEC3 heading;                   /* 0x00 */
    VEC3 wantedHeading;             /* 0x0C */
    float turnSpeed;                /* 0x18 */
    char pad_1C[4];
    float turnAccel;                /* 0x20 */
} DamLawnmowerState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    DamLawnmowerState *state;       /* 0x58 */
} Moby;

typedef struct SpringParams SpringParams;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const SpringParams D_L27_00242828;
extern float sqrtf(float x);
extern void *CONTROLLER_GetData__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetButtonsPressedRightNow__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetWorldLx__FPC14ControllerData(void *data);
extern unsigned int CONTROLLER_GetWorldLy__FPC14ControllerData(void *data);
extern unsigned int CONTROLLER_GetWorldButtonLeft__FUi(unsigned int buttons);
extern unsigned int CONTROLLER_GetWorldButtonRight__FUi(unsigned int buttons);
extern float PLAYER_IN_NormalizeJoyVals__Fl(long value);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *accel, const VEC3 *dir, const SpringParams *params);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

/* Scales the ground part of a vector to the given length. */
static __inline__ void SetLengthXZ(VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-07f)
        return;
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void CopyXZ(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

void DamLawnmower_UpdatePlayerInput__FP4Moby(Moby *self)
{
    DamLawnmowerState *state = self->state;
    void *data = CONTROLLER_GetData__FUi(2);
    unsigned int buttons = CONTROLLER_GetButtonsPressedRightNow__FUi(2);
    int lx = CONTROLLER_GetWorldLx__FPC14ControllerData(data);
    int ly = CONTROLLER_GetWorldLy__FPC14ControllerData(data);
    float x = PLAYER_IN_NormalizeJoyVals__Fl(lx);
    float y = PLAYER_IN_NormalizeJoyVals__Fl(ly);
    const MATRIX4 *camera;

    if (__builtin_fabsf(x) <= 0.025f) {
        if (CONTROLLER_GetWorldButtonLeft__FUi(buttons))
            x = 1.0f;
        else if (CONTROLLER_GetWorldButtonRight__FUi(buttons))
            x = -1.0f;
    }
    if (__builtin_fabsf(y) <= 0.025f) {
        if (buttons & 4)
            y = 1.0f;
        else if (buttons & 8)
            y = -1.0f;
    }
    camera = GetCameraMatrix();
    if (camera != 0 && (__builtin_fabsf(y) >= 0.025f || __builtin_fabsf(x) >= 0.025f)) {
        VEC3 stick;
        VEC3 dir;

        stick.x = x;
        stick.z = y;
        stick.y = 0.0f;
        dir.x = stick.z * camera->row[2].x;
        dir.z = stick.z * camera->row[2].z;
        dir.x += camera->row[0].x * stick.x;
        dir.z += camera->row[0].z * stick.x;
        dir.y = 0.0f;
        SetLengthXZ(&dir, 1.0f);
        CopyXZ(&state->wantedHeading, &dir);
        state->wantedHeading.y = 0.0f;
    }
    GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&self->matrix, &state->turnSpeed, &state->turnAccel, &state->wantedHeading, &D_L27_00242828);
}
