/* electricXplo_Spawn__FP4MobyP4VEC4ff -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates an electric explosion object at a position and starts it with the
 * two given values. Returns the new object, or 0 when none could be made.
 */

typedef struct Moby Moby;

typedef struct VEC4 {
    float x;    /* 0x0 */
    float y;    /* 0x4 */
    float z;    /* 0x8 */
    float w;    /* 0xC */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up;    /* 0x10 */
    VEC4 fwd;   /* 0x20 */
    VEC4 pos;   /* 0x30 */
} MATRIX4;

extern const MATRIX4 g_identityMatrix;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const MATRIX4 *m, int n);
extern void electricXplo_Create__FP4Mobyff(Moby *self, float a, float b);

#define COPY_VEC4(dst, src) \
    ((dst).x = (src).x, (dst).y = (src).y, (dst).z = (src).z, (dst).w = (src).w)

Moby *electricXplo_Spawn__FP4MobyP4VEC4ff(Moby *owner, VEC4 *pos, float a, float b)
{
    MATRIX4 matrix;
    Moby *moby;

    COPY_VEC4(matrix.fwd, g_identityMatrix.fwd);
    COPY_VEC4(matrix.right, g_identityMatrix.right);
    COPY_VEC4(matrix.up, g_identityMatrix.up);
    matrix.pos.w = g_identityMatrix.pos.w;
    matrix.pos.x = pos->x;
    matrix.pos.y = pos->y;
    matrix.pos.z = pos->z;
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x1A4357EB, 0, &matrix, 0);
    if (moby == 0)
        return 0;
    electricXplo_Create__FP4Mobyff(moby, a, b);
    return moby;
}
