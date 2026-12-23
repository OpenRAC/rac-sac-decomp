/* CalcViewportMtx__10McpLoadingPA3_fPC7ApeRectff -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the matrix that maps the clip space to a rectangle of the screen,
 * with the centre and the depth scale of the loading screen.
 */

typedef struct ApeRect {
    unsigned short x;                       /* 0x00 */
    unsigned short y;                       /* 0x02 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} ApeRect;

typedef struct McpLoading {
    char pad_000[0x244];
    float depthScale;                       /* 0x244 */
    char pad_248[0x8];
    float centerX;                          /* 0x250 */
    float centerY;                          /* 0x254 */
} McpLoading;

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

void CalcViewportMtx__10McpLoadingPA3_fPC7ApeRectff(McpLoading *self, float (*mtx)[4], const ApeRect *rect, float offsetX, float offsetY)
{
    float scale = self->depthScale * 0.0625f;

    SetMatrix(mtx,
        (float)rect->width * 0.5f, 0.0f, 0.0f, 0.0f,
        0.0f, -(float)rect->height * 0.5f, 0.0f, 0.0f,
        0.0f, 0.0f, -scale, 0.0f,
        self->centerX + offsetX, self->centerY + offsetY, scale, 1.0f);
}
