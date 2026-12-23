/* ThermOpticGlasses_DrawDecoding__FP4Moby -- 2164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the picture of the scanned target as a four by four grid. While the
 * picture is being decoded, each tile whose timer still runs is drawn as four
 * tinted copies that slide together; afterwards the picture is drawn whole.
 */

typedef struct ScreenVert {
    int uv;                                 /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z, w;                       /* 0x08 */
} ScreenVert;

typedef struct GlassesState {
    int unk_00;                             /* 0x00 */
    struct Moby *target;                    /* 0x04 */
    char pad_08[0x60];                      /* 0x08 */
    float tileTime[4][4];                   /* 0x68 */
} GlassesState;

typedef struct Moby {
    char pad_00[0x45];                      /* 0x00 */
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];                      /* 0x46 */
    GlassesState *state;                    /* 0x58 */
} Moby;

extern unsigned int ThermOpticTarget_GetTargetMaterialID__FP4Moby(Moby *moby);
extern unsigned int DRAW_SetMaterialBlend__FUi14DRAW_BlendMode(unsigned int material, int blend);
extern unsigned int DRAW_SetMaterialLayer__FUi10DRAW_Layer(unsigned int material, int layer);
extern unsigned int DRAW_SetMaterialBloom__FUi14DRAW_BloomMode(unsigned int material, int bloom);
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);
extern ScreenVert *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);
extern const unsigned int D_L01_002ADED0[4];

#define TILE_SIZE 30
#define PICTURE_X 94
#define PICTURE_Y 40

#define PUT_VERT(v, texel, tint, px, py)                                                \
    do {                                                                                \
        (v)->uv = (texel);                                                              \
        (v)->x = (px);                                                                  \
        (v)->y = (py);                                                                  \
        (v)->z = -1;                                                                    \
        (v)->color = (tint);                                                            \
    } while (0)

#define PUT_TINTED_VERT(v, texel, tint, px, py)                                         \
    do {                                                                                \
        (v)->uv = (texel);                                                              \
        (v)->color = (tint);                                                            \
        (v)->x = (px);                                                                  \
        (v)->y = (py);                                                                  \
        (v)->z = -1;                                                                    \
    } while (0)

#define PUT_CORNER(v, texel, tint, px, py)                                              \
    do {                                                                                \
        ScreenVert *corner = (v) + 1;                                                   \
                                                                                        \
        PUT_TINTED_VERT(corner, texel, tint, px, py);                                   \
    } while (0)

#define DRAW_QUAD(material, uv0, uv1, tint, x0, y0, x1, y1)                             \
    {                                                                                   \
        ScreenVert *vert = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(                \
            2, material, 0);                                                            \
                                                                                        \
        if (vert == 0) {                                                                \
            return;                                                                     \
        }                                                                               \
        PUT_VERT(vert, uv0, tint, x0, y0);                                              \
        PUT_CORNER(vert, uv1, tint, x1, y1);                                            \
    }

static __inline__ int Greater(float a, float b)
{
    return a > b;
}

void ThermOpticGlasses_DrawDecoding__FP4Moby(Moby *moby)
{
    GlassesState *state = moby->state;
    int width;
    int height;
    unsigned int material;
    unsigned int glow;

    material = ThermOpticTarget_GetTargetMaterialID__FP4Moby(state->target);
    material = DRAW_SetMaterialBlend__FUi14DRAW_BlendMode(material, 3);
    material = DRAW_SetMaterialLayer__FUi10DRAW_Layer(material, 30);
    material = DRAW_SetMaterialBloom__FUi14DRAW_BloomMode(material, 0);
    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 10);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 2);
    glow = DRAW_SetMaterialBlend__FUi14DRAW_BlendMode(material, 1);
    DRAW_GetTextureSize__FPiT0i(&width, &height, material >> 20);

    if (moby->mode == 1) {
        float tileSize = 0.25f;
        int done = 1;
        unsigned int col;
        unsigned int row;

        for (col = 0; col < 4; col++) {
            for (row = 0; row < 4; row++) {
                int decoding = Greater(state->tileTime[col][row], 0.0f);
                float left = col * tileSize;
                float right = (col + 1) * tileSize;
                float top = row * tileSize;
                float bottom = (row + 1) * tileSize;
                int x0 = col * TILE_SIZE + PICTURE_X;
                int y0 = row * TILE_SIZE + PICTURE_Y;
                int x1 = col * TILE_SIZE + PICTURE_X + TILE_SIZE;
                int y1 = row * TILE_SIZE + PICTURE_Y + TILE_SIZE;

                if (decoding) {
                    unsigned int i;

                    done = 0;
                    state->tileTime[col][row] -= 0.12f;
                    if (state->tileTime[col][row] <= 0.0f) {
                        state->tileTime[col][row] = 0.0f;
                    }
                    for (i = 0; i < 4; i++) {
                        ScreenVert *vert = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(2, material, 0);
                        unsigned int shift;
                        unsigned int u0;
                        unsigned int u1;
                        unsigned int v0;
                        unsigned int v1;
                        int uv0;
                        int uv1;

                        if (vert == 0) {
                            return;
                        }
                        shift = state->tileTime[col][row];
                        u0 = i < 2 ? left * width - shift : left * width + shift;
                        u1 = i < 2 ? right * width - shift : right * width + shift;
                        v0 = i & 1 ? top * height - shift : top * height + shift;
                        v1 = i & 1 ? bottom * height - shift : bottom * height + shift;
                        uv0 = u0 | v0 << 16;
                        uv1 = u1 | v1 << 16;
                        PUT_VERT(vert, uv0, D_L01_002ADED0[i], x0, y0);
                        PUT_CORNER(vert, uv1, D_L01_002ADED0[i], x1, y1);
                    }
                } else {
                    int uv0 = (unsigned int)(left * width) | (unsigned int)(top * height) << 16;
                    int uv1 = (unsigned int)(right * width) | (unsigned int)(bottom * height) << 16;

                    DRAW_QUAD(material, uv0, uv1, 0xFFFFFFFF, x0, y0, x1, y1);
                    DRAW_QUAD(glow, uv0, uv1, 0xFFFFFFFF, x0, y0, x1, y1);
                }
            }
        }
        if (done) {
            moby->mode = 2;
        }
    } else if (moby->mode == 2) {
        int uv = width | height << 16;

        DRAW_QUAD(material, 0, uv, 0xFFFFFFFF, PICTURE_X, PICTURE_Y,
                  PICTURE_X + 4 * TILE_SIZE, PICTURE_Y + 4 * TILE_SIZE);
        DRAW_QUAD(glow, 0, uv, 0xFFFFFFFF, PICTURE_X, PICTURE_Y,
                  PICTURE_X + 4 * TILE_SIZE, PICTURE_Y + 4 * TILE_SIZE);
    }
}
