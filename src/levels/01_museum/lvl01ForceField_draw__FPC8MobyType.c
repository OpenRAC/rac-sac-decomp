/* lvl01ForceField_draw__FPC8MobyType -- 760 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every visible force field: two scrolling layers of one texture, then an
 * overlay with a second texture.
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

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct ForceFieldState {
    float scrollU[2];               /* 0x00 */
    float scrollV[2];               /* 0x08 */
    float overlayU;                 /* 0x10 */
    float overlayV;                 /* 0x14 */
} ForceFieldState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    ForceFieldState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

extern unsigned int D_L01_003B24B8;
extern unsigned int D_L01_003B24BC;

extern void DRAW_DrawTessellated3dCard__FPC4VEC3N20ffffffUiUiUiUi(
    const VEC3 *pos, const VEC4 *right, const VEC4 *up, float width, float height, float u0,
    float u1, float v0, float v1, unsigned int color0, unsigned int color1,
    unsigned int texture, unsigned int flags);

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

static __inline__ void SubtractScaled(VEC3 *out, const VEC4 *dir, float scale)
{
    out->x -= dir->x * scale;
    out->y -= dir->y * scale;
    out->z -= dir->z * scale;
}

static __inline__ void DrawLayer(const Moby *moby, float u0, float u1, float v0, float v1,
                                 unsigned int color0, unsigned int color1, const unsigned int *texture)
{
    VEC3 pos;

    AddScaled(&pos, &moby->matrix.pos, &moby->matrix.up, 3.0f);
    SubtractScaled(&pos, &moby->matrix.right, -2.65f);
    DRAW_DrawTessellated3dCard__FPC4VEC3N20ffffffUiUiUiUi(
        &pos, &moby->matrix.right, &moby->matrix.up, 6.0f, 4.7f,
        u0, u1, v0, v1, color0, color1, *texture, 0);
}

void lvl01ForceField_draw__FPC8MobyType(const MobyType *type)
{
    int i;

    for (i = 0; i < 2; i++) {
        Moby *moby;

        for (moby = type->mobys; moby != type->mobys + type->numMobys; moby++) {
            if ((moby->flags & 0x21) == 0x01) {
                const ForceFieldState *state = moby->state;
                float width = 9.4f;

                DrawLayer(moby, state->scrollU[i], state->scrollU[i] + width,
                          state->scrollV[i], state->scrollV[i] + 12.0f,
                          0xFF9900, 0xFF77BB55, &D_L01_003B24B8);
            }
        }
    }

    {
        Moby *moby;

        for (moby = type->mobys; moby != type->mobys + type->numMobys; moby++) {
            const ForceFieldState *state = moby->state;

            if ((moby->flags & 0x21) == 0x01) {
                float width = 23.5f;

                DrawLayer(moby, state->overlayU, state->overlayU + width,
                          state->overlayV, state->overlayV + 0.1875f,
                          0x990000, 0xFF99BB77, &D_L01_003B24BC);
            }
        }
    }
}
