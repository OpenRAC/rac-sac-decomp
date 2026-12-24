/* func_0010A9A8 -- 208 bytes.
 *
 * A function of the boot executable at 0x0010A9A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds the three rows of a rotation from three angles: the product of a
 * rotation about the z axis by the third angle and the matrix that
 * func_0010A8F0 makes of the first two.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff.c.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

/* The three local matrices lie 48 bytes apart in the frame: 16-byte aligned. */
typedef struct {
    Vec3 row[3];
} __attribute__((aligned(16))) MATRIX3;

extern void func_00107158(MATRIX3 *m, float angle);
extern void func_0010A8F0(MATRIX3 *matrix, float first, float second);
extern void func_00107D48(MATRIX3 *out, const MATRIX3 *a, const MATRIX3 *b);

void func_0010A9A8(Vec3 *a, Vec3 *b, Vec3 *c, float x, float y, float z)
{
    MATRIX3 roll;
    MATRIX3 yawPitch;
    MATRIX3 product;

    func_00107158(&roll, z);
    func_0010A8F0(&yawPitch, x, y);
    func_00107D48(&product, &roll, &yawPitch);
    *a = product.row[0];
    *b = product.row[1];
    *c = product.row[2];
}
