/* CURSOR_Update__Ff -- 864 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the cursor with the analog stick, keeps it on the screen, fades it in or
 * out and queues its drawing.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Cursor {
    VEC2 screenPos;                         /* 0x00 */
    VEC4 worldPos;                          /* 0x08 */
    float speed;                            /* 0x18 */
    float acceleration;                     /* 0x1C */
    unsigned int icon;                      /* 0x20 */
    float alpha;                            /* 0x24 */
    float scaleX;                           /* 0x28 */
    float scaleY;                           /* 0x2C */
    unsigned int color;                     /* 0x30 */
    unsigned int player;                    /* 0x34 */
    unsigned char active;                   /* 0x38 */
    unsigned char screenOnly;               /* 0x39 */
} Cursor;

extern Cursor D_L01_0031C590;

typedef struct CursorTuning {
    float acceleration;
    float deceleration;
    float maxSpeed;
} CursorTuning;

typedef struct ControllerState ControllerState;

extern CursorTuning D_L01_002945C0;
extern VEC4 G_ZeroVector;
extern char HUD_CallbackQuePreRender[];

extern ControllerState *CONTROLLER_GetState__FUi(unsigned int player);
extern float CONTROLLER_GetWorldStickX__FPC15ControllerState(const ControllerState *state);
extern float CONTROLLER_GetWorldStickY__FPC15ControllerState(const ControllerState *state);
extern void CURSOR_GetScreenPos__FP4VEC2PC4VEC4(VEC2 *screen, const VEC4 *world);
extern void CURSOR_ProjectToWorld__FP4VEC4(VEC4 *world);
extern void CURSOR_Render__FPv(void *data);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed,
    float acceleration, float deceleration, float maxSpeed);
extern void CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(void *queue, void (*callback)(void *),
    void *data);

typedef struct Result {
    unsigned char value;
} Result;

static __inline__ Result NearlyEqual(float a, float b, float epsilon)
{
    Result result;

    result.value = __builtin_fabsf(a - b) <= epsilon;
    return result;
}

static __inline__ Result VectorsEqual(const VEC4 *a, const VEC4 *b)
{
    Result equal;

    equal.value = 0;

    if (NearlyEqual(a->x, b->x, 0.00001f).value && NearlyEqual(a->y, b->y, 0.00001f).value
        && NearlyEqual(a->z, b->z, 0.00001f).value) {
        equal.value = 1;
    }
    return equal;
}

static __inline__ void SetVector(VEC4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low) {
        return low;
    }
    if (*value > *high) {
        return high;
    }
    return value;
}

static __inline__ float ClampUnit(const float *value)
{
    float low = 0.0f;
    float high = 1.0f;

    return *Clamp(value, &low, &high);
}

void CURSOR_Update__Ff(float dt)
{
    if (D_L01_0031C590.active) {
        ControllerState *state = CONTROLLER_GetState__FUi(D_L01_0031C590.player);
        float stickX = CONTROLLER_GetWorldStickX__FPC15ControllerState(state);
        float stickY = CONTROLLER_GetWorldStickY__FPC15ControllerState(state);

        if (!D_L01_0031C590.screenOnly && !VectorsEqual(&D_L01_0031C590.worldPos, &G_ZeroVector).value) {
            CURSOR_GetScreenPos__FP4VEC2PC4VEC4(&D_L01_0031C590.screenPos, &D_L01_0031C590.worldPos);
        }
        SetVector(&D_L01_0031C590.worldPos, 0.0f, 0.0f, 0.0f);
        D_L01_0031C590.alpha += dt;
        if (stickX != 0.0f || stickY != 0.0f) {
            GU_AccelDescelFrameCorrect__FPffT0fff(&D_L01_0031C590.speed, 1.0f, &D_L01_0031C590.acceleration,
                D_L01_002945C0.acceleration, D_L01_002945C0.deceleration, D_L01_002945C0.maxSpeed);
        } else {
            GU_AccelDescelFrameCorrect__FPffT0fff(&D_L01_0031C590.speed, 0.0f, &D_L01_0031C590.acceleration,
                D_L01_002945C0.acceleration, D_L01_002945C0.deceleration, D_L01_002945C0.maxSpeed);
            if (D_L01_0031C590.speed < 0.06f) {
                D_L01_0031C590.speed = 0.0f;
            }
        }
        D_L01_0031C590.screenPos.x += stickX * D_L01_0031C590.speed * dt;
        D_L01_0031C590.screenPos.y += stickY * D_L01_0031C590.speed * dt;
        D_L01_0031C590.screenPos.x = ClampUnit(&D_L01_0031C590.screenPos.x);
        D_L01_0031C590.screenPos.y = ClampUnit(&D_L01_0031C590.screenPos.y);
        if (!D_L01_0031C590.screenOnly) {
            CURSOR_ProjectToWorld__FP4VEC4(&D_L01_0031C590.worldPos);
        }
    } else {
        D_L01_0031C590.alpha -= dt;
    }
    D_L01_0031C590.alpha = ClampUnit(&D_L01_0031C590.alpha);
    CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(HUD_CallbackQuePreRender, CURSOR_Render__FPv, 0);
}
