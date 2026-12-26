/* OmniKeyForceField_Draw__FPC8MobyType -- 1504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the force fields of a type: two scrolling layers, then a flash that is brightest when the
 * wall is half open.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

typedef struct ForceFieldConfig {
    char pad_00[4];
    unsigned int frontTop;                     /* 0x04 */
    unsigned int frontBottom;                  /* 0x08 */
    unsigned int backTop;                      /* 0x0C */
    unsigned int backBottom;                   /* 0x10 */
} ForceFieldConfig;

typedef struct ForceFieldState {
    char pad_00[8];
    VEC3 right;                             /* 0x08 */
    float f14;                              /* 0x14 */
    VEC3 up;                                /* 0x18 */
    char pad_24[0x14];
    VEC3 pos;                               /* 0x38 */
    float f44;                              /* 0x44 */
    float width;                            /* 0x48 */
    float fullWidth;                        /* 0x4C */
    float height;                           /* 0x50 */
    float frontU;                           /* 0x54 */
    float frontV;                           /* 0x58 */
    float backU;                            /* 0x5C */
    float backV;                            /* 0x60 */
} ForceFieldState;

typedef struct FieldMoby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    const ForceFieldConfig *config;         /* 0x54 */
    ForceFieldState *state;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x18];
} FieldMoby;

typedef struct FieldType {
    char pad_00[0xC];
    FieldMoby *mobys;                       /* 0x0C */
    char pad_10[0x2C];
    int count;                              /* 0x3C */
} FieldType;

extern unsigned int D_L04_003D4194;
extern unsigned int D_L04_003D4198;
extern unsigned int D_L04_003D419C;

struct DrawObj;
extern struct DrawObj *DRAW_DrawTessellated3dCard__FPC4VEC3N20ffffffUiUiUiUi(
    const VEC3 *pos, const VEC3 *right, const VEC3 *up, float width, float height, float u0,
    float u1, float v0, float v1, unsigned int color0, unsigned int color1, unsigned int texture,
    unsigned int flags);

static __inline__ unsigned int Lerp(const unsigned int *from, unsigned int to, float t)
{
    return (unsigned int)((float)(to - *from) * t) + *from;
}

static __inline__ unsigned int FadeAlpha(const unsigned int *color, float t)
{
    unsigned int zero = 0;

    return Lerp(&zero, (*color >> 24) & 0xFF, t);
}

static __inline__ unsigned int WithAlpha(unsigned int color, unsigned int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static __inline__ void MoveBy(VEC3 *out, const VEC3 *direction, float distance)
{
    out->x += direction->x * distance;
    out->y += direction->y * distance;
    out->z += direction->z * distance;
}

void OmniKeyForceField_Draw__FPC8MobyType(const FieldType *type)
{
    const FieldMoby *moby;
    const FieldMoby *other;
    const FieldMoby *last;

    for (moby = type->mobys; moby != type->mobys + type->count; moby++) {
        if ((moby->flags & 0x21) == 1 && moby->mode != 2) {
            const ForceFieldState *state = moby->state;
            const ForceFieldConfig *config = moby->config;
            float open = state->width / state->fullWidth;
            unsigned int topAlpha = FadeAlpha(&config->frontTop, open);
            unsigned int bottomAlpha = FadeAlpha(&config->frontBottom, open);
            unsigned int top = WithAlpha(config->frontTop, topAlpha);
            unsigned int bottom = WithAlpha(config->frontBottom, bottomAlpha);
            float u0 = state->frontU;
            float u1 = state->height * 3.0f + u0;
            float v0 = state->frontV;
            float v1 = state->fullWidth * 3.0f + v0;
            VEC3 pos;

            Copy3(&pos, &state->pos);
            MoveBy(&pos, &state->up, state->fullWidth * 0.5f);
            DRAW_DrawTessellated3dCard__FPC4VEC3N20ffffffUiUiUiUi(
                &pos, &state->right, &state->up, state->width, state->height * 2.0f, u0, u1, v0, v1,
                bottom, top, D_L04_003D4194, 0);
        }
    }
    for (other = type->mobys; other != type->mobys + type->count; other++) {
        if ((other->flags & 0x21) == 1 && other->mode != 2) {
            const ForceFieldState *state = other->state;
            const ForceFieldConfig *config = other->config;
            float open = state->width / state->fullWidth;
            unsigned int topAlpha = FadeAlpha(&config->backTop, open);
            unsigned int bottomAlpha = FadeAlpha(&config->backBottom, open);
            unsigned int top = WithAlpha(config->backTop, topAlpha);
            unsigned int bottom = WithAlpha(config->backBottom, bottomAlpha);
            float u0 = state->backU;
            float u1 = state->height * 5.0f + u0;
            float v0 = state->backV;
            float v1 = state->fullWidth * 0.01f + v0;
            VEC3 pos;

            Copy3(&pos, &state->pos);
            MoveBy(&pos, &state->up, state->fullWidth * 0.5f);
            DRAW_DrawTessellated3dCard__FPC4VEC3N20ffffffUiUiUiUi(
                &pos, &state->right, &state->up, state->width, state->height * 2.0f, u0, u1, v0, v1,
                bottom, top, D_L04_003D4198, 0);
        }
    }
    for (last = type->mobys; last != type->mobys + type->count; last++) {
        if ((last->flags & 0x21) == 1 && last->mode != 2) {
            const ForceFieldState *state = last->state;
            const ForceFieldConfig *config = last->config;
            float flash = state->width / state->fullWidth;
            unsigned int color;
            VEC3 pos;

            if (flash < 0.5f)
                flash = flash + flash;
            else
                flash = 1.0f - (flash - 0.5f) * 2.0f;
            color = WithAlpha(config->backTop, (int)(flash * 255.0f));
            Copy3(&pos, &state->pos);
            MoveBy(&pos, &state->up, state->fullWidth * 0.5f);
            DRAW_DrawTessellated3dCard__FPC4VEC3N20ffffffUiUiUiUi(
                &pos, &state->right, &state->up, state->fullWidth, state->height * 2.0f, 0.0f, 1.0f,
                0.0f, 1.0f, color, color, D_L04_003D419C, 0);
        }
    }
}
