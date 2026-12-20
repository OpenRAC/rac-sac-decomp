/* DRAW_GetScreenDepth__FPC4VEC3PC18DRAW_RenderContext -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Transforms a point by the render context's third and fourth matrix columns
 * and returns the depth as a screen value offset by the context's bias. A
 * point with a near-zero homogeneous w returns 0xFFFF.
 */

typedef struct VEC3 {
    float x;                     /* 0x00 */
    float y;                     /* 0x04 */
    float z;                     /* 0x08 */
} VEC3;

typedef struct DRAW_RenderContext {
    unsigned char pad_00[0x08];
    float m02;                   /* 0x08 */
    float m03;                   /* 0x0C */
    unsigned char pad_10[0x08];
    float m12;                   /* 0x18 */
    float m13;                   /* 0x1C */
    unsigned char pad_20[0x08];
    float m22;                   /* 0x28 */
    float m23;                   /* 0x2C */
    unsigned char pad_30[0x08];
    float m32;                   /* 0x38 */
    float m33;                   /* 0x3C */
    unsigned char pad_40[0x88];
    float depth_bias;            /* 0xC8 */
} DRAW_RenderContext;

int DRAW_GetScreenDepth__FPC4VEC3PC18DRAW_RenderContext(const VEC3 *pos,
                                                                const DRAW_RenderContext *rctx)
{
    float bias = rctx->depth_bias;
    float w = pos->x * rctx->m03 + pos->y * rctx->m13 + pos->z * rctx->m23 + rctx->m33;
    float z = pos->x * rctx->m02 + pos->y * rctx->m12 + pos->z * rctx->m22 + rctx->m32;

    if (w < 1.0e-4f) {
        return 0xFFFF;
    }
    return (int)(bias + z / w);
}
