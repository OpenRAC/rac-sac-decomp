/* func_001071D0 -- 68 bytes.
 *
 * A function of the boot executable at 0x001071D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates a vector about the X axis by an angle in radians. The output may be
 * the input vector.
 */

typedef struct {
    float m[9];
} MATRIX3;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

extern void func_00107068(MATRIX3 *out, float angle);
extern void func_00109BC8(VEC3 *out, const MATRIX3 *mat, const VEC3 *v);

void func_001071D0(VEC3 *out, const VEC3 *v, float angle)
{
    MATRIX3 rotation;

    func_00107068(&rotation, angle);
    func_00109BC8(out, &rotation, v);
}
