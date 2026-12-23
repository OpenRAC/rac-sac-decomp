/* CalcViewportMtx__16AglRenderSurfaceR6AMtx44PC7ApeRectff -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the matrix that maps the clip space to a rectangle of the screen,
 * with the centre and the depth scale of the platform.
 */

typedef struct AMtx44 {
    float m[4][4];                          /* 0x00 */
} AMtx44;

typedef struct ApeRect {
    unsigned short x;                       /* 0x00 */
    unsigned short y;                       /* 0x02 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} ApeRect;

typedef struct PlatformGlobals {
    char pad_000[0x344];
    float depthScale;                       /* 0x344 */
    char pad_348[0x8];
    float centerX;                          /* 0x350 */
    float centerY;                          /* 0x354 */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;

static __inline__ void SetRow(float *row, float x, float y, float z, float w)
{
    row[0] = x;
    row[1] = y;
    row[2] = z;
    row[3] = w;
}

/* Fills the whole matrix, row by row. */
static __inline__ void SetMatrix(float (*mtx)[4],
    float xx, float xy, float xz, float xw,
    float yx, float yy, float yz, float yw,
    float zx, float zy, float zz, float zw,
    float wx, float wy, float wz, float ww)
{
    SetRow(mtx[0], xx, xy, xz, xw);
    SetRow(mtx[1], yx, yy, yz, yw);
    SetRow(mtx[2], zx, zy, zz, zw);
    SetRow(mtx[3], wx, wy, wz, ww);
}

void CalcViewportMtx__16AglRenderSurfaceR6AMtx44PC7ApeRectff(AMtx44 *mtx, const ApeRect *rect, float offsetX, float offsetY)
{
    float scale = gplatformGlobals.depthScale * 0.0625f;

    SetMatrix(mtx->m,
        (float)rect->width * 0.5f, 0.0f, 0.0f, 0.0f,
        0.0f, -(float)rect->height * 0.5f, 0.0f, 0.0f,
        0.0f, 0.0f, -scale, 0.0f,
        gplatformGlobals.centerX + offsetX, gplatformGlobals.centerY + offsetY, scale, 1.0f);
}
