/* func_FE_008120 -- 2276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the controller and the camera, and switches the free camera on or off when two
 * buttons go down in the same frame. While it is on, the second function here is the update
 * function of the camera: the sticks and buttons move and turn it.
 * The retail code also tests one of the two buttons again at the end and reads the pressed
 * buttons once more without using them. The camera function sets the right axis and the first
 * row of its matrix before it computes them, and tests the button for the way down where it
 * must be pressed. It stores intermediate vectors that nothing reads, and copies the position
 * and the axes with a fourth component that was never set. The vectors move and turn first hold
 * intermediate results for the axes of the matrix: the retail code keeps them in the same
 * places on the stack.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuAdd(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ vfreg EeVuMul(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vmul.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* Every component of a times the x component of s. */
static __inline__ vfreg EeVuMulX(vfreg a, vfreg s)
{
    vfreg r;

    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(s));
    return r;
}

/* The bits of a float in the x component of a vector register, by way of a general register.
   Two statements: the scheduler moves other instructions between them. */
static __inline__ vfreg EeVuFromFloat(float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    return r;
}

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* Every component of a times a float; the float and the result have registers of their own. */
static __inline__ vfreg EeVuScaleFloat(vfreg a, float s)
{
    int t;
    vfreg f;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(f) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(f));
    return r;
}

/* Copies a vector. The vector operators build their result in a temporary and copy it with this. */
static __inline__ void Assign(AVec3 *out, const AVec3 *v)
{
    EeVuStore(out, EeVuLoad(v));
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

extern AVec3 *__aml__5AVec3f(AVec3 *v, float s);

static __inline__ void SetXYZ(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

typedef struct MATRIX4 {
    float m[4][4];                      /* 0x00 */
} MATRIX4;

typedef struct ControllerState ControllerState;

typedef struct Ape {
    char pad_00[4];
    float frameTime;                    /* 0x04 */
} Ape;

extern const AVec3 _10AVec3Const$ZERO;
extern const AVec3 _10AVec3Const$UNIT_Y;
extern const AMtx _9AMtxConst$IDENTITY;
extern MATRIX4 g_artViewerCamWorldMat;
extern MATRIX4 g_cam_worldMat;
extern AVec3 D_FE_0013F570;
extern int D_FE_0013F580;
extern AVec3 D_FE_0013F590;
extern int D_FE_0013F5A0;
extern Ape *Inst__3Ape(void);
extern void CONTROLLER_Update__Fv(void);
extern void CAMERA_PreUpdate__Fv(void);
extern void CAMERA_Update__Fv(void);
extern void CAMERA_CommitToDisplay__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int context);
extern unsigned int CONTROLLER_GetButtonsDown__FUi(unsigned int context);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int flags);
extern void CAMERA_SetDisplaySystem__F14CameraSystemID(int system);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
    int system, MATRIX4 *(*update)(float *fov, float *roll, int system, void *data), void *data);
extern const ControllerState *CONTROLLER_GetState__FUi(unsigned int context);
extern int CONTROLLER_GetRawRStickX__FPC15ControllerState(const ControllerState *state);
extern int CONTROLLER_GetRawRStickY__FPC15ControllerState(const ControllerState *state);
extern int CONTROLLER_GetRawStickX__FPC15ControllerState(const ControllerState *state);
extern int CONTROLLER_GetRawStickY__FPC15ControllerState(const ControllerState *state);
extern AVec3 *Mul__5AVec3RC4AMtx(AVec3 *self, const AMtx *mtx);
extern AMtx *MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(AMtx *out, const AVec3 *axis, float angle);
static MATRIX4 *func_FE_0081F8(float *fov, float *roll, int system, void *data);

void func_FE_008120(void)
{
    CONTROLLER_Update__Fv();
    CAMERA_PreUpdate__Fv();
    CAMERA_Update__Fv();
    CAMERA_CommitToDisplay__Fv();
    if ((CONTROLLER_GetButtonsPressed__FUi(1) & 0x200) && (CONTROLLER_GetButtonsPressed__FUi(1) & 0x2000)) {
        if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(4)) {
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(1, func_FE_0081F8, 0);
            CAMERA_SetDisplaySystem__F14CameraSystemID(1);
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(13, 0);
        } else if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(13)) {
            CAMERA_SetDisplaySystem__F14CameraSystemID(0);
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        }
    }
    if (CONTROLLER_GetButtonsPressed__FUi(1) & 0x2000)
        CONTROLLER_GetButtonsPressed__FUi(1);
}

/* Sets the height. */
static __inline__ void SetY(AVec3 *v, float y) { v->y = y; }

static __inline__ AVec3 *AssignRef(AVec3 *out, const AVec3 *v)
{
    Assign(out, v);
    return out;
}

/* The vector with the length one. The two last vectors hold the intermediate results. */
static __inline__ void SetNormalized(AVec3 *out, const AVec3 *v, AVec3 *result, AVec3 *unit)
{
    AVec3 *self = AssignRef(unit, v);

    __aml__5AVec3f(self, EeRsqrt(1.0f, Dot(unit, unit)));
    Assign(result, unit);
    Assign(out, result);
}

/* The cross product, by way of a temporary. */
static __inline__ void CrossVia(AVec3 *out, const AVec3 *a, const AVec3 *b, AVec3 *temp)
{
    EeVuStore(temp, EeVuCross(EeVuLoad(a), EeVuLoad(b)));
    Assign(out, temp);
}

static __inline__ void AssignMtx(AMtx *out, const AMtx *in)
{
    Assign(&out->r[0], &in->r[0]);
    Assign(&out->r[1], &in->r[1]);
    Assign(&out->r[2], &in->r[2]);
    Assign(&out->r[3], &in->r[3]);
}

static MATRIX4 *func_FE_0081F8(float *fov, float *roll, int system, void *data)
{
    AVec3 position;
    AVec3 forward;
    AVec3 up;
    AVec3 right;
    AVec3 result;
    AVec3 unit;
    float one = 1.0f;
    float frameTime;
    float speed;
    unsigned int buttons;
    float turnX;
    float turnY;
    float moveX;
    float moveY;
    const ControllerState *state = CONTROLLER_GetState__FUi(1);

    g_artViewerCamWorldMat = g_cam_worldMat;
    SetXYZ(&position, g_artViewerCamWorldMat.m[3][0], g_artViewerCamWorldMat.m[3][1], g_artViewerCamWorldMat.m[3][2]);
    SetXYZ(&forward, g_artViewerCamWorldMat.m[2][0], g_artViewerCamWorldMat.m[2][1], g_artViewerCamWorldMat.m[2][2]);
    SetXYZ(&up, g_artViewerCamWorldMat.m[1][0], g_artViewerCamWorldMat.m[1][1], g_artViewerCamWorldMat.m[1][2]);
    Assign(&right, &_10AVec3Const$ZERO);
    SetNormalized(&forward, &forward, &result, &unit);
    if (!D_FE_0013F580) {
        SetXYZ(&D_FE_0013F570, 6.0f, 3.0f, 6.0f);
        D_FE_0013F580 = 1;
    }
    if (!D_FE_0013F5A0) {
        SetXYZ(&D_FE_0013F590, 1.25663706f, 0.785398163f, 0.0f);
        D_FE_0013F5A0 = 1;
    }
    frameTime = Inst__3Ape()->frameTime;
    {
        AMtx mtx;
        AVec3 move;
        AVec3 turn;

        AssignMtx(&mtx, &_9AMtxConst$IDENTITY);
        Assign(&mtx.r[2], &forward);
        CrossVia(&unit, &mtx.r[1], &mtx.r[2], &turn);
        SetNormalized(&mtx.r[0], &unit, &result, &move);
        CrossVia(&turn, &mtx.r[0], &mtx.r[1], &unit);
        SetNormalized(&mtx.r[2], &turn, &move, &result);
        Assign(&move, &_10AVec3Const$ZERO);
        buttons = CONTROLLER_GetButtonsDown__FUi(0);
        speed = Inst__3Ape()->frameTime * 75.0f;
        if ((buttons & 0x100) != (buttons & 0x200)) {
            if (buttons & 0x200)
                SetY(&move, 1.0f);
            else if (buttons & 0x100)
                SetY(&move, -1.0f);
        }
        turn.x = 0.0f;
        turn.y = 0.0f;
        turn.z = 0.0f;
        turnX = CONTROLLER_GetRawRStickX__FPC15ControllerState(state) / 32767.0f;
        turnY = CONTROLLER_GetRawRStickY__FPC15ControllerState(state) / 32767.0f;
        moveX = CONTROLLER_GetRawStickX__FPC15ControllerState(state) / 32767.0f;
        moveY = CONTROLLER_GetRawStickY__FPC15ControllerState(state) / 32767.0f;
        if (turnY > 0.5f)
            turn.y = one;
        else if (turnY < -0.5f)
            turn.y = -one;
        if (turnX < -0.5f)
            turn.x = one;
        else if (turnX > 0.5f)
            turn.x = -one;
        if ((buttons & 4) || moveY < -0.5f)
            move.z += speed;
        if ((buttons & 8) || moveY > 0.5f)
            move.z -= speed;
        if ((buttons & 1) || moveX < -0.5f)
            move.x += speed;
        if ((buttons & 2) || moveX > 0.5f)
            move.x -= speed;
        if (buttons & 0x80) {
            EeVuStore(&result, EeVuMulX(EeVuLoad(&move), EeVuFromFloat(1.5f)));
            Assign(&move, &result);
            EeVuStore(&result, EeVuMulX(EeVuLoad(&turn), EeVuFromFloat(1.5f)));
            Assign(&turn, &result);
        }
        move.x *= EeAbs(move.x);
        move.y *= EeAbs(move.y);
        move.z *= EeAbs(move.z);
        EeVuStore(&result, EeVuMul(EeVuLoad(&D_FE_0013F570), EeVuLoad(&move)));
        Assign(&move, &result);
        EeVuStore(&result, EeVuScaleFloat(EeVuLoad(&move), frameTime));
        Assign(&move, &result);
        EeVuStore(&result, EeVuAdd(EeVuLoad(Mul__5AVec3RC4AMtx(&move, &mtx)), EeVuLoad(&position)));
        Assign(&position, &result);
        turn.x *= EeAbs(turn.x);
        turn.y *= EeAbs(turn.y);
        {
            AMtx pitch;
            AMtx yaw;
            AVec3 side;
            AVec3 sideUnit;

            MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(&pitch, &mtx.r[0], turn.y * D_FE_0013F590.x * frameTime);
            MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(&yaw, &_10AVec3Const$UNIT_Y, turn.x * D_FE_0013F590.y * frameTime);
            Mul__5AVec3RC4AMtx(&forward, &pitch);
            Mul__5AVec3RC4AMtx(&forward, &yaw);
            SetNormalized(&forward, &forward, &result, &unit);
            Mul__5AVec3RC4AMtx(&up, &pitch);
            Mul__5AVec3RC4AMtx(&up, &yaw);
            SetNormalized(&up, &up, &result, &unit);
            CrossVia(&result, &up, &forward, &side);
            Assign(&right, &result);
            SetNormalized(&right, &right, &side, &sideUnit);
            g_artViewerCamWorldMat.m[3][0] = position.x;
            g_artViewerCamWorldMat.m[3][1] = position.y;
            g_artViewerCamWorldMat.m[3][2] = position.z;
            g_artViewerCamWorldMat.m[2][0] = forward.x;
            g_artViewerCamWorldMat.m[2][1] = forward.y;
            g_artViewerCamWorldMat.m[2][2] = forward.z;
            g_artViewerCamWorldMat.m[1][0] = up.x;
            g_artViewerCamWorldMat.m[1][1] = up.y;
            g_artViewerCamWorldMat.m[1][2] = up.z;
            g_artViewerCamWorldMat.m[0][0] = right.x;
            g_artViewerCamWorldMat.m[0][1] = right.y;
            g_artViewerCamWorldMat.m[0][2] = right.z;
        }
    }
    return &g_artViewerCamWorldMat;
}
