/* Update__9GBP_Wheelf -- 3512 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drives a gadget bot that has jumped into a wheel. First it glides to the wheel and turns to
 * face along it, then it runs with the stick or the buttons and sets its animation from the
 * speed, and at the end it glides out to the side it was looking at. A tenth of a second of pushing
 * sideways or a button press throw it out.
 *
 * The first phase tests whether the start direction is level and reads the same timer in both
 * cases. The compiler joined the two reads; the retail code shows them in the test, which it
 * still makes although nothing uses its answer, and in the load behind it.
 *
 * Two results of that phase that nothing reads, the comparison of the heights of the two
 * directions and the range check of the timer, leave no instruction of their own; the retail
 * code shows them in the registers and the order of the code around them. Their exact text is
 * not known.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct ANIM_State {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} ANIM_State;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x8];
    ANIM_State *anim;               /* 0x48 */
} Moby;

typedef struct WheelData {
    VEC3 startPos;                  /* 0x00 */
    VEC3 startDir;                  /* 0x0C */
    VEC3 offset;                    /* 0x18 */
    Moby *wheel;                    /* 0x24 */
    float time;                     /* 0x28 */
    int phase;                      /* 0x2C */
    float speed;                    /* 0x30 */
    float accel;                    /* 0x34 */
    float sideTime;                 /* 0x38 */
    unsigned char left;             /* 0x3C */
} WheelData;

typedef struct StateMachine {
    char pad_00[0xC];
    WheelData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct SpringParams {
    float acceleration;             /* 0x00 */
    float deceleration;             /* 0x04 */
    float maxSpeed;                 /* 0x08 */
} SpringParams;

extern "C" {
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const SpringParams D_L04_002CCC60;

extern float sqrtf(float x);
extern void GetWheelPos__9GBP_WheelP4VEC3(State *self, VEC3 *out);
extern void KickOut__9GBP_Wheel(State *self);
extern void GadgetBotWheel_GetDir__FP4MobyP4VEC3(Moby *wheel, VEC3 *out);
extern void GadgetBotWheel_GetOutDir__FP4MobyP4VEC3(Moby *wheel, VEC3 *out);
extern int GadgetBotWheel_CanMove__FP4Mobyb(Moby *wheel, int forward);
extern void MOBY_Moved__FP4Moby(Moby *m);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern void *CONTROLLER_GetData__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetButtonsPressedRightNow__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetWorldLx__FPC14ControllerData(void *data);
extern unsigned int CONTROLLER_GetWorldLy__FPC14ControllerData(void *data);
extern unsigned int CONTROLLER_GetWorldButtonLeft__FUi(unsigned int buttons);
extern unsigned int CONTROLLER_GetWorldButtonRight__FUi(unsigned int buttons);
extern float PLAYER_IN_NormalizeJoyVals__Fl(long value);
extern bool GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(const VEC4 *forward, const VEC2 *point);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration, float deceleration, float maxSpeed);
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

/* Smooth step between two values. */
static __inline__ float SmoothLerp(const float *from, const float *to, float t)
{
    float t2;

    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    t2 = t * t;
    return (*to - *from) * (t2 * -2.0f * t + t2 * 3.0f) + *from;
}

static __inline__ void SmoothLerpVec(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    out->x = SmoothLerp(&from->x, &to->x, t);
    out->y = SmoothLerp(&from->y, &to->y, t);
    out->z = SmoothLerp(&from->z, &to->z, t);
}

static __inline__ bool IsNearlyZero(float value, float limit)
{
    return fabsf(value) <= limit;
}

/* Moves a timer on and stops it at one. */
static __inline__ void AdvanceTimer(WheelData *data)
{
    data->time += 1.0f / (0.5f * 25.0f);
    if (data->time > 1.0f) {
        data->time = 1.0f;
    }
}

static __inline__ void Normalize(VEC3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (length2 < 9.53674316e-07f)
        return;
    scale = 1.0f / sqrtf(length2);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void SetLength2(VEC2 *v, float length)
{
    float scale = v->x * v->x + v->y * v->y;

    if (scale < 9.53674316e-07f)
        return;
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->y = scale * v->y;
}

/* Turns the bot so that its side follows from its front. */
static __inline__ void UpdateRight(Moby *moby)
{
    moby->matrix.right.x = moby->matrix.forward.z;
    moby->matrix.right.y = 0.0f;
    moby->matrix.right.z = -moby->matrix.forward.x;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float DotFlat(const VEC2 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->z;
}

static __inline__ void ScaleFlat(VEC2 *out, const VEC4 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->z;
}

static __inline__ void AddScaledFlat(VEC2 *out, const VEC4 *v, float s)
{
    out->x += v->x * s;
    out->y += v->z * s;
}

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

extern "C" void Update__9GBP_Wheelf(State *self, float dt)
{
    WheelData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    if (data->phase == 0) {
        VEC3 target;
        VEC3 dir;
        VEC3 *forward;

        AdvanceTimer(data);
        GetWheelPos__9GBP_WheelP4VEC3(self, &target);
        target.y = moby->matrix.pos.y;
        SmoothLerpVec((VEC3 *)&moby->matrix.pos, &data->startPos, &target, data->time);
        forward = (VEC3 *)&moby->matrix.forward;
        GadgetBotWheel_GetDir__FP4MobyP4VEC3(data->wheel, &dir);
        float time;
        float limit = 0.00001f;
        int level = IsNearlyZero(data->startDir.y, limit);
        if (level & 0xFF) {
            time = data->time;
        } else {
            time = data->time;
        }
        int close = dir.y - data->startDir.y < limit && dir.y - data->startDir.y > -limit;
        SmoothLerpVec(forward, &data->startDir, &dir, time);
        int gliding = data->time > 0.0f && data->time < 1.0f;
        Normalize(forward);
        SetVec3((VEC3 *)&moby->matrix.right, forward->z, 0.0f, -forward->x);
        MOBY_Moved__FP4Moby(moby);
        if (data->time >= 1.0f) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
            data->time = 0.0f;
            data->phase = 1;
        }
    } else if (data->phase == 1) {
        void *pad;
        unsigned int buttons;
        int lx;
        int ly;
        float x;
        float y;
        float speed;
        float rate;
        int anim;

        GetWheelPos__9GBP_WheelP4VEC3(self, (VEC3 *)&moby->matrix.pos);
        MOBY_Moved__FP4Moby(moby);
        pad = CONTROLLER_GetData__FUi(2);
        buttons = CONTROLLER_GetButtonsPressedRightNow__FUi(2);
        lx = CONTROLLER_GetWorldLx__FPC14ControllerData(pad);
        ly = CONTROLLER_GetWorldLy__FPC14ControllerData(pad);
        x = PLAYER_IN_NormalizeJoyVals__Fl(lx);
        y = PLAYER_IN_NormalizeJoyVals__Fl(ly);
        if (fabsf(x) <= 0.025f) {
            if (CONTROLLER_GetWorldButtonLeft__FUi(buttons))
                x = 1.0f;
            else if (CONTROLLER_GetWorldButtonRight__FUi(buttons))
                x = -1.0f;
        }
        if (fabsf(y) <= 0.025f) {
            if (buttons & 4)
                y = 1.0f;
            else if (buttons & 8)
                y = -1.0f;
        }
        speed = 0.0f;
        if (fabsf(y) >= 0.1f || fabsf(x) >= 0.1f) {
            VEC2 dir;
            float along;

            ScaleFlat(&dir, &GetCameraMatrix()->forward, y);
            AddScaledFlat(&dir, &GetCameraMatrix()->right, x);
            SetLength2(&dir, 1.0f);
            along = DotFlat(&dir, &moby->matrix.forward);
            speed = along;
            if (!GadgetBotWheel_CanMove__FP4Mobyb(data->wheel, along >= 0.0f))
                speed = 0.0f;
            if (fabsf(along) <= 0.25f)
                data->sideTime += 1.0f - fabsf(along);
            else
                data->sideTime = 0.0f;
            data->left = !GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(&moby->matrix.forward, &dir);
        }
        if (data->sideTime >= 0.1f * 25.0f || (buttons & 0x60)) {
            KickOut__9GBP_Wheel(self);
            return;
        }
        GU_AccelDescelFrameCorrect__FPffT0fff(&data->speed, speed, &data->accel, D_L04_002CCC60.acceleration, D_L04_002CCC60.deceleration, D_L04_002CCC60.maxSpeed);
        rate = fabsf(data->speed);
        if (rate <= 0.2f) {
            anim = 3;
        } else if (data->speed > 0.0f) {
            if (data->speed < 0.8f)
                anim = 5;
            else
                anim = 6;
        } else {
            if (data->speed < -0.8f)
                anim = 0x1C;
            else
                anim = 0x13;
        }
        if (MOBY_GetMobyAnim__FPC4Moby(moby) != anim)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.125f, 0, 1, 0.0f);
        moby->anim->speed = rate;
        GadgetBotWheel_GetDir__FP4MobyP4VEC3(data->wheel, (VEC3 *)&moby->matrix.forward);
        UpdateRight(moby);
    } else if (data->phase == 2) {
        VEC3 from;
        VEC3 out;
        VEC3 to;
        VEC3 dir;
        VEC3 *forward;

        AdvanceTimer(data);
        GetWheelPos__9GBP_WheelP4VEC3(self, &from);
        from.y = moby->matrix.pos.y;
        GadgetBotWheel_GetOutDir__FP4MobyP4VEC3(data->wheel, &out);
        if (data->left)
            AddScaled(&to, &from, &out, 0.75f);
        else
            AddScaled(&to, &from, &out, -0.75f);
        SmoothLerpVec((VEC3 *)&moby->matrix.pos, &from, &to, data->time);
        forward = (VEC3 *)&moby->matrix.forward;
        GadgetBotWheel_GetDir__FP4MobyP4VEC3(data->wheel, &dir);
        if (!data->left)
            Negate(&out);
        SmoothLerpVec(forward, &dir, &out, data->time);
        Normalize(forward);
        SetVec3((VEC3 *)&moby->matrix.right, forward->z, 0.0f, -forward->x);
        MOBY_Moved__FP4Moby(moby);
        if (data->time >= 1.0f)
            data->phase = 3;
    }
}
