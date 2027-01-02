/* func_L01_017440 -- 1684 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the debug camera: the start button and right on the directional pad held together switch the
 * controller between the game and the camera, the left stick turns the view, the other buttons move
 * it along its axes, change its speed, and stop the time of the game or let it run one step. When
 * asked for, the player is carried along in front of the camera.
 *
 * Without effect: after the moves the speed is tested against its range and nothing is done with
 * the answer, so the compiler removes the test. It only shows in the register of the address of the
 * speed: it is one that calls keep and that is taken neither by the address of the previous context
 * nor by that of the camera matrix, although the last use left stands in front of the calls.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;
    VEC4 up;
    VEC4 forward;
    VEC4 pos;
} MATRIX4;

typedef struct ControllerState {
    unsigned int held;              /* 0x00 */
} ControllerState;

typedef struct Player {
    char pad_000[0x1D4];
    float groundHeight;             /* 0x1D4 */
    float lastHeight;               /* 0x1D8 */
} Player;

#define CONTEXT_CAMERA 0x10

extern unsigned char D_L01_0024D1F4;
extern unsigned char D_L01_0024D1F5;
extern float D_L01_0024D1F8;
extern unsigned int D_L01_0024D1FC;
extern unsigned int D_L01_0024D200;
extern float D_L01_0024D204;
extern unsigned char D_L01_0024D208;
extern float D_L01_0031A604;
extern float D_L01_0031A608;
extern MATRIX4 g_flyCamMat;
extern Player *g_pActivePlayer;

extern ControllerState *CONTROLLER_GetState__FUi(unsigned int context);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int context);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern float CONTROLLER_GetWorldStickX__FPC15ControllerState(const ControllerState *state);
extern float CONTROLLER_GetWorldStickY__FPC15ControllerState(const ControllerState *state);
extern void VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(MATRIX4 *m, float yaw, float pitch);
extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *pos);

/* Remembers the controller context and makes it the active one. */
static __inline__ void SetContext(unsigned int context)
{
    D_L01_0024D1FC = context;
    CONTROLLER_SetActiveContext__FUi(context);
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void ClampPitch(float *out, float x)
{
    float result;

    if (x < -1.57079637f)
        result = -1.57079637f;
    else if (x > 1.57079637f)
        result = 1.57079637f;
    else
        result = x;
    *out = result;
}

static __inline__ int IsFlying(void)
{
    return D_L01_0024D1FC == CONTEXT_CAMERA;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159274f)
        angle -= 6.28318548f;
    else if (angle < -3.14159274f)
        angle += 6.28318548f;
    return angle;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void SubScaled(VEC4 *out, const VEC4 *v, float scale)
{
    out->x -= v->x * scale;
    out->y -= v->y * scale;
    out->z -= v->z * scale;
}

void func_L01_017440(void)
{
    ControllerState *state = CONTROLLER_GetState__FUi(D_L01_0024D1FC);
    unsigned int held;
    unsigned int pressed;
    float one;
    float step;
    float turn;
    float x;
    float y;

    if (state == 0)
        return;
    held = state->held;
    pressed = CONTROLLER_GetButtonsPressed__FUi(D_L01_0024D1FC);
    if ((held & 0x402) == 0x402) {
        held &= ~0x402;
        pressed &= ~0x402;
        if (D_L01_0024D200 == 0) {
            unsigned int context = CONTEXT_CAMERA;

            if (!IsFlying()) {
                D_L01_0024D200 = context;
                SetContext(context);
            } else {
                D_L01_0024D200 = 2;
            }
        }
    } else if (D_L01_0024D200 != 0) {
        SetContext(D_L01_0024D200);
        D_L01_0024D200 = 0;
    }
    if (!IsFlying())
        return;

    if (pressed & 4) {
        D_L01_0024D204 *= 2.0f;
        if (D_L01_0024D204 > 256.0f)
            D_L01_0024D204 = 256.0f;
    }
    if (pressed & 8) {
        D_L01_0024D204 *= 0.5f;
        if (D_L01_0024D204 < 0.00390625f)
            D_L01_0024D204 = 0.00390625f;
    }
    D_L01_0024D1F4 = 0;
    if (pressed & 0x800) {
        if (!D_L01_0024D1F5) {
            D_L01_0024D1F5 = 1;
            D_L01_0024D1F8 = 1e30f;
        } else {
            D_L01_0024D1F4 = 1;
            D_L01_0024D1F8 = 0.5f;
        }
    }
    if (D_L01_0024D1F5 && (held & 0x800)) {
        D_L01_0024D1F8 -= 1.0f / 25.0f;
        if (D_L01_0024D1F8 < 0.0f) {
            D_L01_0024D1F5 = 0;
            D_L01_0024D1F4 = 0;
        }
    }

    one = 1.0f;
    turn = *Min(&D_L01_0024D204, &one) * (90.0f * 3.1415927f / 180.0f * (1.0f / 25.0f));
    step = D_L01_0024D204 * (9.0f * (1.0f / 25.0f));
    x = CONTROLLER_GetWorldStickX__FPC15ControllerState(state);
    y = CONTROLLER_GetWorldStickY__FPC15ControllerState(state);
    D_L01_0031A608 += turn * (y * y * y);
    ClampPitch(&D_L01_0031A608, D_L01_0031A608);
    D_L01_0031A604 -= turn * (x * x * x);
    D_L01_0031A604 = WrapAngle(D_L01_0031A604);
    VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(&g_flyCamMat, D_L01_0031A604, D_L01_0031A608);

    if (held & 0x200)
        AddScaled(&g_flyCamMat.pos, &g_flyCamMat.forward, step);
    if (held & 0x100)
        SubScaled(&g_flyCamMat.pos, &g_flyCamMat.forward, step);
    if (CHEAT_IsActive__FUi(3)) {
        if (held & 0x40)
            AddScaled(&g_flyCamMat.pos, &g_flyCamMat.right, step);
        if (held & 0x20)
            SubScaled(&g_flyCamMat.pos, &g_flyCamMat.right, step);
    } else {
        if (held & 0x20)
            AddScaled(&g_flyCamMat.pos, &g_flyCamMat.right, step);
        if (held & 0x40)
            SubScaled(&g_flyCamMat.pos, &g_flyCamMat.right, step);
    }
    if (held & 0x10)
        AddScaled(&g_flyCamMat.pos, &g_flyCamMat.up, step);
    if (held & 0x80)
        SubScaled(&g_flyCamMat.pos, &g_flyCamMat.up, step);

    if (D_L01_0024D204 < 0.00390625f || D_L01_0024D204 > 256.0f) {
        /* nothing is done with a speed out of range */
    }

    if (D_L01_0024D208) {
        MATRIX4 m = g_flyCamMat;
        VEC3 target;

        target.x = m.forward.x * 3.5f + m.pos.x;
        target.z = m.forward.z * 3.5f + m.pos.z;
        target.y = m.forward.y * 3.5f + m.pos.y - 0.25f;
        PLAYER_SetPosition__FPC4VEC3(&target);
        g_pActivePlayer->groundHeight = target.y;
        g_pActivePlayer->lastHeight = target.y;
    }
}
