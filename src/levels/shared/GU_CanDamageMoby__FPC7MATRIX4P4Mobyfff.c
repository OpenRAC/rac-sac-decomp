/* GU_CanDamageMoby__FPC7MATRIX4P4Mobyfff -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests whether an object can be hit from a matrix: it must lie within the
 * height band and the planar distance, and inside the cone around the matrix's
 * forward direction.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_16_013D40.c.
 */
typedef struct MATRIX4 {
    float row[4][4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

extern float sqrtf(float);
extern float fabsf(float);

static __inline__ void Sub3(float *d, const float *a, const float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

static __inline__ void Scale3(float *d, float s)
{
    d[0] = d[0] * s;
    d[1] = d[1] * s;
    d[2] = d[2] * s;
}

static __inline__ float Dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

int GU_CanDamageMoby__FPC7MATRIX4P4Mobyfff(const MATRIX4 *matrix, Moby *moby, float height, float limit2, float threshold)
{
    float v[4];
    float d2;

    Sub3(v, moby->matrix.row[3], matrix->row[3]);
    if (height < fabsf(v[1])) {
        return 0;
    }
    d2 = v[0] * v[0] + v[2] * v[2];
    if (limit2 < d2) {
        return 0;
    }
    v[1] = 0.0f;
    Scale3(v, 1.0f / sqrtf(d2));
    return threshold <= Dot3(v, matrix->row[2]);
}
