/* Begin__16GadgetBotInWheel -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the in-wheel state: takes over the wheel's position and heading and
 * blends to the matching animation.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct WheelData {
    char pad_00[0x18];
    VEC3 pos;                       /* 0x18 */
    int unk_24;                     /* 0x24 */
} WheelData;

typedef struct Wheel {
    char pad_00[0xC];
    WheelData *data;                /* 0x0C */
} Wheel;

typedef struct GadgetBotState {
    char pad_000[0x19C];
    Wheel *wheel;                   /* 0x19C */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state;          /* 0x58 */
} Moby;

typedef struct InWheelData {
    VEC3 pos;                       /* 0x00 */
    int unk_0C;                     /* 0x0C */
    unsigned char unk_10;           /* 0x10 */
} InWheelData;

typedef struct GadgetBotContext {
    char pad_00[0xC];
    InWheelData *data;              /* 0x0C */
    Moby *moby;                     /* 0x10 */
} GadgetBotContext;

typedef struct GadgetBotInWheel {
    int unk_00;                     /* 0x00 */
    GadgetBotContext *context;      /* 0x04 */
} GadgetBotInWheel;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void Copy(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void Begin__16GadgetBotInWheel(GadgetBotInWheel *self)
{
    InWheelData *data = self->context->data;
    Moby *moby = self->context->moby;
    WheelData *wheel = moby->state->wheel->data;

    Copy(&data->pos, &wheel->pos);
    data->unk_0C = wheel->unk_24;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 3, 0.125f, 0, 1, 0.0f);
    data->unk_10 = 0;
}
