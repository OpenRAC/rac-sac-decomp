/* Update__13GBP_BiteLeverf -- 1492 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the bite: eases the bot to the lever while pulling it, holds the lever,
 * and lets go on a button press or when the lever stops being active.
 * Both kinds of lever start the same animation and phase, written out in each
 * branch as in the retail code.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Controller Controller;
typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                /* 0x10 */
} MobyAnim;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x48 - 0x44];
    MobyAnim *anim;             /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    Controller *controller;     /* 0x58 */
};

typedef struct BiteLeverData {
    VEC3 startForward;          /* 0x00 */
    VEC3 startPos;              /* 0x0C */
    float time;                 /* 0x18 */
    int phase;                  /* 0x1C */
    Moby *lever;                /* 0x20 */
} BiteLeverData;

typedef struct StateMachine {
    char pad_00[0x0C];
    BiteLeverData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBP_BiteLever {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} GBP_BiteLever;

extern unsigned char D_L04_00289A1C;
extern float sqrtf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *widget);
extern void GadgetBotLever_Pull__FP4MobyT0(Moby *lever, Moby *moby);
extern void GadgetBotLever_Release__FP4MobyT0(Moby *lever, Moby *moby);
extern int GadgetBotLever_DearLeverAreYouAToggleLeverQuestionMark__FP4Moby(Moby *lever);
extern void GetBiteLeverPos__13GBP_BiteLeverP4VEC3P4Moby(GBP_BiteLever *self, VEC3 *out, Moby *lever);

static __inline__ float Ease(const float *from, const float *to, float t)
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

static __inline__ void EaseVec(VEC4 *out, const VEC3 *from, const VEC3 *to, float t)
{
    out->x = Ease(&from->x, &to->x, t);
    out->y = Ease(&from->y, &to->y, t);
    out->z = Ease(&from->z, &to->z, t);
}

static __inline__ void CopyVec(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 9.5367431640625e-07f)) {
        float length = sqrtf(lengthSquared);
        float scale = 1.0f / length;
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void SetVec(VEC4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void Update__13GBP_BiteLeverf(GBP_BiteLever *self, float dt)
{
    BiteLeverData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    if (data->phase == 0) {
        VEC3 pos;
        VEC3 leverForward;
        VEC4 *forward;

        if (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 0.45f) {
            GadgetBotLever_Pull__FP4MobyT0(data->lever, moby);
        }
        data->time += 1.0f / (0.5f * 25.0f);
        if (data->time > 1.0f) {
            data->time = 1.0f;
        }
        GetBiteLeverPos__13GBP_BiteLeverP4VEC3P4Moby(self, &pos, 0);
        pos.y = moby->pos.y;
        EaseVec(&moby->pos, &data->startPos, &pos, data->time);
        CopyVec(&leverForward, &data->lever->forward);
        forward = &moby->forward;
        EaseVec(forward, &data->startForward, &leverForward, data->time);
        Normalize(forward);
        SetVec(&moby->right, forward->z, 0.0f, -forward->x);
        MOBY_Moved__FP4Moby(moby);
        if (data->time >= 1.0f) {
            data->phase = 1;
            data->time = 0.0f;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x16, 0.125f, 0, 1, data->time);
        }
    } else if (data->phase == 1) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (!GadgetBotLever_DearLeverAreYouAToggleLeverQuestionMark__FP4Moby(data->lever)) {
                D_L04_00289A1C = 1;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x17, 0.125f, 0, 1, 0.0f);
                data->phase = 2;
            } else {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x17, 0.125f, 0, 1, 0.0f);
                data->phase = 2;
            }
        }
    } else if (data->phase == 2) {
        if ((CONTROLLER_GetButtonsPressed__FUi(2) & 0x20)
            || !GadgetBotWidgetShared_IsActive__FP4Moby(data->lever)) {
            GadgetBotLever_Release__FP4MobyT0(data->lever, moby);
            data->lever = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x18, 0.125f, 0, 1, 0.0f);
            data->phase = 3;
        }
    }
}
