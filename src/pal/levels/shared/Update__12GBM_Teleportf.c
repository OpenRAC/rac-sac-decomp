/* Update__12GBM_Teleportf -- 2084 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the teleport effect of a card: waits for its trigger, then stretches, lifts,
 * narrows and finally restores the object, easing the scale in each phase.
 *
 * Each phase sets the scale to 1.0 before the easing overwrites it, the second phase
 * eases from 2.0 to 2.0, and the last phase works out whether its end is reached
 * without using the answer; the retail code does the same.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Trigger Trigger;
typedef struct ApeObj ApeObj;
typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct CardParams {
    char pad_00[0x44];
    const Trigger *trigger;         /* 0x44 */
} CardParams;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0xC];
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    CardParams *params;             /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
} Moby;

typedef struct TeleportState {
    float time;                     /* 0x00, 0 to 1 within the phase */
    float height;                   /* 0x04, current scale of the up axis */
    float width;                    /* 0x08, current scale of the other axes */
    int phase;                      /* 0x0C */
    float baseY;                    /* 0x10 */
} TeleportState;

typedef struct GBM_Context {
    char pad_00[0xC];
    TeleportState *state;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} GBM_Context;

typedef struct GBM_Teleport {
    int unk_00;                     /* 0x00 */
    GBM_Context *context;           /* 0x04 */
} GBM_Teleport;

extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
                                                         const void *pos, float f0, float f1,
                                                         int flag, float f2, float f3, float f4);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);
extern void CardDrawCB__12GBM_TeleportPC18DRAW_RenderContextPv(const DRAW_RenderContext *context,
                                                               void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
    void (*callback)(const DRAW_RenderContext *context, void *data), void *data,
    unsigned int flags);

static __inline__ int IsVisible(const Moby *moby)
{
    return (moby->flags & 0x20) == 0;
}

static __inline__ int NearlyEqual(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

/* Smooth interpolation that settles on the ends. */
static __inline__ float SmoothStep(float t, const float *from, const float *to)
{
    float t2;

    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    t2 = t * t;
    return (*to - *from) * (t2 * -2.0f * t + t2 * 3.0f) + *from;
}

/* Advances the timer and eases the value; tells whether the end is reached. */
static __inline__ unsigned char StepEase(float *value, float *timer, float step, float from, float to)
{
    unsigned char done;

    *timer += step;
    if (*timer > 1.0f)
        *timer = 1.0f;
    *value = SmoothStep(*timer, &from, &to);
    done = NearlyEqual(*timer, 1.0f);
    if (done)
        return 1;
    return 0;
}

static __inline__ void ScaleAxis(VEC4 *axis, float scale)
{
    axis->x *= scale;
    axis->y *= scale;
    axis->z *= scale;
}

void Update__12GBM_Teleportf(GBM_Teleport *self, float dt)
{
    Moby *moby = self->context->moby;
    CardParams *params = moby->params;
    TeleportState *state = self->context->state;

    if (state->phase == 0) {
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xF29C4C65, 0xB379F02, &moby->pos, 1.0f,
                                                          1.0f, 1, 1.0f, 1.0f, 1.0f);
            moby->flags &= ~0x20;
            state->phase = 1;
            state->time = 0.0f;
        }
        if (moby->object != 0)
            SetVisible__6ApeObjbT1(moby->object, IsVisible(moby), 0);
    }

    if (state->phase == 1) {
        float scale = 1.0f;
        unsigned char done = StepEase(&scale, &state->time, 1.0f / (0.15f * 25.0f), 0.1f, 2.0f);

        ScaleAxis(&moby->up, scale / state->height);
        state->height = scale;
        moby->pos.y = Lerp(state->baseY, state->baseY - 1.0f, state->time);
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
            CardDrawCB__12GBM_TeleportPC18DRAW_RenderContextPv, self, 0);
        if (done) {
            state->baseY = moby->pos.y;
            state->phase = 2;
            state->time = 0.0f;
        }
    } else if (state->phase == 2) {
        float scale = 1.0f;
        unsigned char done = StepEase(&scale, &state->time, 1.0f / (0.1f * 25.0f), 2.0f, 2.0f);

        ScaleAxis(&moby->up, scale / state->height);
        state->height = scale;
        moby->pos.y = Lerp(state->baseY, state->baseY - 1.0f, state->time);
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
            CardDrawCB__12GBM_TeleportPC18DRAW_RenderContextPv, self, 0);
        if (done) {
            state->phase = 3;
            state->time = 0.0f;
        }
    } else if (state->phase == 3) {
        float scale = 1.0f;
        unsigned char done = StepEase(&scale, &state->time, 1.0f / (0.1f * 25.0f), 2.0f, 0.1f);
        float width;
        float ratio;

        ScaleAxis(&moby->up, scale / state->height);
        state->height = scale;
        width = state->time * 0.4f + 0.1f;
        ratio = width / state->width;
        ScaleAxis(&moby->forward, ratio);
        ScaleAxis(&moby->right, ratio);
        state->width = width;
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
            CardDrawCB__12GBM_TeleportPC18DRAW_RenderContextPv, self, 0);
        if (done) {
            state->phase = 4;
            state->time = 0.0f;
        }
    } else if (state->phase == 4) {
        float scale = 1.0f;
        unsigned char done = StepEase(&scale, &state->time, 1.0f / (0.25f * 25.0f), 0.1f, 1.0f);
        float width;
        float ratio;

        ScaleAxis(&moby->up, scale / state->height);
        state->height = scale;
        width = state->time * 0.5f + 0.5f;
        ratio = width / state->width;
        ScaleAxis(&moby->forward, ratio);
        ScaleAxis(&moby->right, ratio);
        state->width = width;
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
            CardDrawCB__12GBM_TeleportPC18DRAW_RenderContextPv, self, 0);
    }
}
