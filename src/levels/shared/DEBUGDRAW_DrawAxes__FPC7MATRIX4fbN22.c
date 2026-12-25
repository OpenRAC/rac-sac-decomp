/* DEBUGDRAW_DrawAxes__FPC7MATRIX4fbN22 -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Widens the matrix of a debug frame to aligned rows. The drawing itself is
 * compiled out: the copy, with its unset w column, is never read.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef union AVec3 {
    u128 q;
    struct {
        float x;
        float y;
        float z;
        float w;
    } f;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

static __inline__ AVec3 *Row(AMtx *self, int i)
{
    return &self->row[i];
}

static __inline__ void Set(AVec3 *self, float x, float y, float z)
{
    self->f.x = x;
    self->f.y = y;
    self->f.z = z;
}

static __inline__ void SetRow(AVec3 *out, const VEC3 *v)
{
    Set(out, v->x, v->y, v->z);
}

/* Widens the four rows; their w stays unset. */
static __inline__ void ToAMtx(AMtx *out, const MATRIX4 *mtx)
{
    AMtx wide;

    SetRow(Row(&wide, 0), (const VEC3 *)&mtx->row[0]);
    SetRow(Row(&wide, 1), (const VEC3 *)&mtx->row[1]);
    SetRow(Row(&wide, 2), (const VEC3 *)&mtx->row[2]);
    SetRow(Row(&wide, 3), (const VEC3 *)&mtx->row[3]);
    *out = wide;
}

void DEBUGDRAW_DrawAxes__FPC7MATRIX4fbN22(const MATRIX4 *mtx, float size, unsigned char drawX,
     unsigned char drawY, unsigned char drawZ)
{
    AMtx axes;

    ToAMtx(&axes, mtx);
}
