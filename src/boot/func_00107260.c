/* func_00107260 -- 68 bytes.
 *
 * A function of the boot executable at 0x00107260; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates a vector about the Z axis by an angle in radians. The output may be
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

extern void func_00107158(MATRIX3 *out, float angle);
extern void func_00109BC8(VEC3 *out, const MATRIX3 *mat, const VEC3 *v);

void func_00107260(VEC3 *out, const VEC3 *v, float angle)
{
    MATRIX3 rotation;

    func_00107158(&rotation, angle);
    func_00109BC8(out, &rotation, v);
}
