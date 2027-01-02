/* JackBomb_ReticleUpdate__FP4Moby -- 436 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the two rings of the bomb's reticle against each other and draws them, getting
 * brighter and changing colour as the timer runs out.
 */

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

struct Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct BombState {
    WorldGridTransientLink link;    /* 0x00 */
    VEC3 direction;                 /* 0x18 */
    VEC3 reticlePos;                /* 0x24 */
    float innerAngle;               /* 0x30 */
    float outerAngle;               /* 0x34 */
    float spinSpeed;                /* 0x38 */
} BombState;

typedef struct Moby {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    BombState *state;               /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

extern const VEC3 G_UpVector;
extern unsigned int D_L11_003CBF08;
extern unsigned int D_L11_003CBF0C;
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern unsigned int COLOR_Scale__FUif(unsigned int color, float scale);
extern void Reticle_DrawImmediate__FPC4VEC3T0fffUiUifUiUif(
    const VEC3 *pos, const VEC3 *normal, float offset, float width, float height,
    unsigned int innerMaterial, unsigned int innerColor, float innerAngle,
    unsigned int outerMaterial, unsigned int outerColor, float outerAngle);

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159274f)
        angle -= 6.28318548f;
    else if (angle < -3.14159274f)
        angle += 6.28318548f;
    return angle;
}

void JackBomb_ReticleUpdate__FP4Moby(Moby *self)
{
    BombState *state = self->state;
    float t;
    unsigned int color;

    state->innerAngle = WrapAngle(state->innerAngle + 30.0f * (3.14159265f / 180.0f) * (1.0f / 25.0f));
    state->outerAngle = WrapAngle(state->outerAngle - 30.0f * (3.14159265f / 180.0f) * (1.0f / 25.0f));
    t = 1.0f - self->timer / 75.0f;
    color = MU_LerpColor__FUiUif(0xFFFF, 0xFF, t * t);
    color = (COLOR_Scale__FUif(color, t) & 0xFFFFFF) | 0xFF000000;
    Reticle_DrawImmediate__FPC4VEC3T0fffUiUifUiUif(
        &state->reticlePos, &G_UpVector, 0.15f, 2.2f * 3.0f, 2.2f * 3.0f, D_L11_003CBF08, color,
        state->innerAngle, D_L11_003CBF0C, color, state->outerAngle);
}
