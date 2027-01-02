/* Update__19GadgetBotGetOnStackf -- 768 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a gadget bot through its jump onto the stack, waits until the bots below
 * are in position, and then sends a distortion pulse from the bot to each of them.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct GadgetBotInStack { char pad_00[8]; } GadgetBotInStack;

typedef struct GadgetBotData {
    char pad_00[0x78];
    GadgetBotInStack inStack;       /* 0x78 */
} GadgetBotData;

typedef struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    GadgetBotData *state;           /* 0x58 */
} Moby;

/* Data of the state while it is active. */
typedef struct StackJump {
    float gravity;                  /* 0x00 */
    float time;                     /* 0x04 */
    float ceiling;                  /* 0x08 */
} StackJump;

typedef struct StateMachine {
    char pad_00[0xC];
    StackJump *transient;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotGetOnStack {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} GadgetBotGetOnStack;

typedef struct GadgetBotStack {
    Moby *bots[3];                  /* 0x00 */
    VEC3 pos;                       /* 0x0C */
    char pad_18[8];
    unsigned char count;            /* 0x20 */
    unsigned char phase;            /* 0x21 */
} GadgetBotStack;

typedef struct CircleConfig { char data[4]; } CircleConfig;
typedef struct DistortPulseConfig { char data[4]; } DistortPulseConfig;
extern GadgetBotStack D_L04_003D26B0;
extern int g_frameCount;
extern int D_L04_00289A24;
extern int D_L04_00289A28;
extern const CircleConfig D_L04_002CCD48;
extern const DistortPulseConfig D_L04_00289A40;
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern int IsInPosition__16GadgetBotInStack(GadgetBotInStack *self);
extern void Circle_Emit__FPC4VEC3N20PC12CircleConfigi(const VEC3 *pos, const VEC3 *right, const VEC3 *forward, const CircleConfig *config, int group);
extern void DistortPulse_Emit__FPC4VEC3T0PC18DistortPulseConfigiP4VEC3(const VEC3 *pos, const VEC3 *dir, const DistortPulseConfig *config, int group, VEC3 *target);
extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyXZ(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 1.0f / 1048576.0f)) {
        float scale = 1.0f / sqrtf(lengthSquared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void Update__19GadgetBotGetOnStackf(GadgetBotGetOnStack *self, float dt)
{
    Moby *moby = self->machine->moby;
    StackJump *jump = self->machine->transient;
    VEC3 center;
    int i, k;

    CopyXZ(&D_L04_003D26B0.pos, &moby->pos);
    if (D_L04_003D26B0.phase != 1)
        return;
    if (moby->pos.y >= jump->ceiling) {
        D_L04_003D26B0.phase = 0;
        return;
    }
    if (jump->time < 0.75f) {
        jump->time += 1.0f / 25.0f;
        if (jump->time > 0.75f)
            jump->time = 0.75f;
        moby->pos.y = D_L04_003D26B0.pos.y + jump->time * 3.0f + jump->gravity * 0.5f * (jump->time * jump->time);
        MOBY_Moved__FP4Moby(moby);
        if ((g_frameCount & 7) == 0)
            Circle_Emit__FPC4VEC3N20PC12CircleConfigi(&D_L04_003D26B0.pos, (VEC3 *)&moby->row[0], (VEC3 *)&moby->row[2], &D_L04_002CCD48, D_L04_00289A24);
    } else {
        for (k = 0; k < D_L04_003D26B0.count - 1; k++) {
            if (!IsInPosition__16GadgetBotInStack(&D_L04_003D26B0.bots[k]->state->inStack))
                return;
        }
        D_L04_003D26B0.phase = 2;
    }

    Copy(&center, &moby->pos);
    center.y += 0.275f;
    for (i = 0; i < D_L04_003D26B0.count - 1; i++) {
        VEC3 dir;
        Moby **bot = &D_L04_003D26B0.bots[i];

        Subtract(&dir, &(*bot)->pos, &center);
        Normalize(&dir);
        DistortPulse_Emit__FPC4VEC3T0PC18DistortPulseConfigiP4VEC3(&center, &dir, &D_L04_00289A40, D_L04_00289A28, &(*bot)->pos);
    }
}
