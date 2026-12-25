/* ThermOpticGlasses_DrawDecodeBackground__Fv -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the two nested panels behind the decoding display of the glasses.
 */

typedef struct ScreenVert {
    int uv;                                 /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z, w;                       /* 0x08 */
} ScreenVert;

extern unsigned int D_L01_003B0DC0;
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);
extern ScreenVert *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);

/* Fills in the two corners of a flat rectangle. */
#define PUT_FIRST(vert, argb, left, top) do { \
    (vert)->uv = 0; \
    (vert)->x = (left); \
    (vert)->y = (top); \
    (vert)->z = -1; \
    (vert)->color = (argb); \
} while (0)

#define PUT_LAST(vert, size, argb, right, bottom) do { \
    ScreenVert *corner = (vert) + 1; \
    corner->uv = (size); \
    corner->color = (argb); \
    corner->x = (right); \
    corner->y = (bottom); \
    corner->z = -1; \
} while (0)

static __inline__ ScreenVert *AllocateMesh(int count, unsigned int material)
{
    return _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(count, material, 0);
}

void ThermOpticGlasses_DrawDecodeBackground__Fv(void)
{
    int width;
    int height;
    int uv;
    ScreenVert *outer;
    ScreenVert *inner;

    DRAW_GetTextureSize__FPiT0i(&width, &height, D_L01_003B0DC0 >> 20);
    uv = width | height << 16;
    outer = AllocateMesh(2, D_L01_003B0DC0);
    if (outer != 0) {
        PUT_FIRST(outer, 0xFF110099, 80, 26);
        PUT_LAST(outer, uv, 0xFF110099, 400, 246);
        inner = AllocateMesh(2, D_L01_003B0DC0);
        if (inner != 0) {
            inner->uv = 0;
            inner->x = 84;
            inner->y = 30;
            inner->z = -1;
            inner->color = 0xFF090066;
            PUT_LAST(inner, uv, 0xFF090066, 396, 242);
        }
    }
}
