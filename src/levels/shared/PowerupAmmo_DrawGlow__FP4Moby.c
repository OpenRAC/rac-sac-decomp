/* PowerupAmmo_DrawGlow__FP4Moby -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the two glow cards of an ammo pickup: a steady one that pulses with
 * the glow phase and a rotating one that shrinks as the pulse grows.
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    unsigned int color;     /* 0x00 */
    unsigned int spinColor; /* 0x04 */
    float size;             /* 0x08 */
    VEC3 offset;            /* 0x0C */
} AmmoGlow;

typedef struct {
    char pad_00[0x18];
    unsigned char ammoType; /* 0x18 */
} PowerupAmmoParams;

typedef struct {
    char pad_00[4];
    float glowPhase; /* 0x04 */
} PowerupAmmoState;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                  /* 0x30 */
    char pad_3C[0x18];
    PowerupAmmoParams *params; /* 0x54 */
    PowerupAmmoState *state;   /* 0x58 */
    char pad_5C[0xC];
    unsigned int tint;         /* 0x68 */
} Moby;

extern AmmoGlow D_L01_002AD7B0[];
extern unsigned int g_powAmmoGlow1Mat;
extern unsigned int g_powAmmoGlow2Mat;
extern unsigned int fptoui(float x);
extern int DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *pos, unsigned int material, float width, float height,
                                                    unsigned int color, int blend, float depth, int flag);
extern void DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int material, float width,
                                                          float height, unsigned int color, float angle, int blend);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float Triangle(float t)
{
    if (t < 0.5f) {
        t *= 2.0f;
    } else {
        t = 1.0f - (t - 0.5f) * 2.0f;
    }
    return t;
}

void PowerupAmmo_DrawGlow__FP4Moby(Moby *self)
{
    PowerupAmmoParams *params = self->params;
    PowerupAmmoState *state = self->state;
    AmmoGlow *glow = &D_L01_002AD7B0[params->ammoType];
    VEC3 pos;
    float phase, pulse, brightness, size, angle;
    unsigned int color, spinColor, alpha;

    if (glow->size == 0.0f) {
        return;
    }
    state->glowPhase += 0.03f;
    if (state->glowPhase > 1.0f) {
        state->glowPhase = 0.0f;
    }
    pulse = Triangle(state->glowPhase);
    phase = state->glowPhase;
    brightness = (self->tint >> 24) & 0xFF;
    alpha = fptoui(Lerp(brightness * 0.5f, brightness, pulse));
    color = (glow->color & 0xFFFFFF) | (alpha << 24);
    spinColor = glow->spinColor;
    angle = phase * 6.2831855f - 3.1415927f;
    size = glow->size * 0.5f * (1.0f - pulse);
    Add(&pos, &self->pos, &glow->offset);
    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&pos, g_powAmmoGlow1Mat, glow->size, glow->size, color, 0, 0.0f, 0);
    DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(&pos, g_powAmmoGlow2Mat, size, size, spinColor, angle, 0);
}
