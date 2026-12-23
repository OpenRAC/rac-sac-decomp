/* DRAW_ApplyDisplay__FPC7MATRIX4N20 -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a view and a projection current: stores both matrices in the render
 * context and rebuilds the rest of it for the viewport.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct DRAW_RenderContext {
    MATRIX4 viewProjection;         /* 0x00 */
    MATRIX4 view;                   /* 0x40 */
    MATRIX4 projection;             /* 0x80 */
    char pad_C0[0x1C];
    float depthBias;                /* 0xDC */
} DRAW_RenderContext;

extern DRAW_RenderContext D_FE_00140CB0;

extern void DRAW_GetViewport__FPiN30(int *x, int *y, int *width, int *height);
extern void func_FE_00F088(DRAW_RenderContext *context, int x, int y, int width, int height, float depthBias, float scaleX, float scaleY, int unk_1, int unk_2);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    *out = *in;
}

void DRAW_ApplyDisplay__FPC7MATRIX4N20(const MATRIX4 *view, const MATRIX4 *scale, const MATRIX4 *projection)
{
    int x, y, width, height;
    float scaleX = scale->m[0][0];
    float scaleY = scale->m[1][1];

    CopyMatrix(&D_FE_00140CB0.view, view);
    CopyMatrix(&D_FE_00140CB0.projection, projection);
    DRAW_GetViewport__FPiN30(&x, &y, &width, &height);
    D_FE_00140CB0.depthBias = 0.0f;
    func_FE_00F088(&D_FE_00140CB0, x, y, width, height, D_FE_00140CB0.depthBias, scaleX, scaleY, 0, 0);
}
