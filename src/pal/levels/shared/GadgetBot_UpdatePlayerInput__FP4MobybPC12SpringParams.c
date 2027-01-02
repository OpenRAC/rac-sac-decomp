/* GadgetBot_UpdatePlayerInput__FP4MobybPC12SpringParams -- 764 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reads the stick and the buttons of the player who steers a gadget bot, turns them
 * into a direction seen from the camera, and turns the bot toward it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct ControllerData ControllerData;
typedef struct SpringParams SpringParams;
typedef struct Moby { MATRIX4 matrix; } Moby;

typedef struct GadgetBotInput {
    char pad_00[0xC];
    VEC3 dir;                       /* 0x0C */
    float turnSpeed;                /* 0x18 */
    char pad_1C[4];
    float turnAngle;                /* 0x20 */
    char pad_24[0x10];
    float speed;                    /* 0x34 */
} GadgetBotInput;

extern GadgetBotInput D_L04_003D2638;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const ControllerData *CONTROLLER_GetData__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetButtonsPressedRightNow__FUi(unsigned int port);
extern int CONTROLLER_GetWorldLx__FPC14ControllerData(const ControllerData *data);
extern int CONTROLLER_GetWorldLy__FPC14ControllerData(const ControllerData *data);
extern float PLAYER_IN_NormalizeJoyVals__Fl(long value);
extern int CONTROLLER_GetWorldButtonLeft__FUi(unsigned int buttons);
extern int CONTROLLER_GetWorldButtonRight__FUi(unsigned int buttons);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *m, float *speed, float *angle, const VEC3 *dir, const SpringParams *params);
extern float sqrtf(float x);

static __inline__ void SetLengthXZ(VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 1.0f / 1048576.0f)) {
        scale = length / sqrtf(scale);
        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

static __inline__ void SetXZ(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void ToCamera(VEC3 *out, const VEC3 *in, const MATRIX4 *m)
{
    out->x = in->z * m->row[2].x;
    out->z = in->z * m->row[2].z;
    out->x += m->row[0].x * in->x;
    out->z += m->row[0].z * in->x;
    out->y = 0.0f;
}

void GadgetBot_UpdatePlayerInput__FP4MobybPC12SpringParams(Moby *self, int moves, const SpringParams *spring)
{
    GadgetBotInput *input = &D_L04_003D2638;
    const ControllerData *data = CONTROLLER_GetData__FUi(2);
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
        ToCamera(&dir, &stick, camera);
        SetLengthXZ(&dir, 1.0f);
        SetXZ(&input->dir, &dir);
        input->dir.y = 0.0f;
        if (moves) {
            float amount = __builtin_fabsf(x) + __builtin_fabsf(y);

            if (amount > 1.0f)
                amount = 1.0f;
            input->speed = amount * (10.0f * (1.0f / 50.0f));
        }
    } else if (moves) {
        input->speed = 0.0f;
    }
    GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&self->matrix, &input->turnSpeed, &input->turnAngle, &input->dir, spring);
}
