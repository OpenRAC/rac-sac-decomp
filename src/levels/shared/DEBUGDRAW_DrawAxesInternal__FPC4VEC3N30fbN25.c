/* DEBUGDRAW_DrawAxesInternal__FPC4VEC3N30fbN25 -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gathers the origin and the three axes of a debug frame in a matrix. The
 * drawing itself is compiled out: the matrix, with its unset w column, is never read.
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

/* Widens a VEC3 to the aligned vector; w stays unset. */
static __inline__ void ToAVec3(AVec3 *out, const VEC3 *v)
{
    AVec3 wide;

    wide.f.x = v->x;
    wide.f.y = v->y;
    wide.f.z = v->z;
    out->q = wide.q;
}

void DEBUGDRAW_DrawAxesInternal__FPC4VEC3N30fbN25(const VEC3 *right, const VEC3 *up, const VEC3 *forward,
                                                  const VEC3 *origin, float size, unsigned char drawX,
                                                  unsigned char drawY, unsigned char drawZ)
{
    AMtx axes;
    AVec3 row0;

    ToAVec3(&row0, right);
    {
        AVec3 row1;

        ToAVec3(&row1, up);
        {
            AVec3 row2;

            ToAVec3(&row2, forward);
            {
                AVec3 row3;

                ToAVec3(&row3, origin);
                axes.row[0] = row0;
                axes.row[1] = row1;
                axes.row[2] = row2;
                axes.row[3] = row3;
            }
        }
    }
}
