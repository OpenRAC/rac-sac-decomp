/* func_00107C68 -- 56 bytes.
 *
 * A function of the boot executable at 0x00107C68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies the 3 by 3 part of a 4 by 4 matrix in place by a rotation about
 * the Y axis, by an angle in radians. The fourth column and the translation
 * row keep their values.
 */

typedef struct {
    float m[9];
} MATRIX3;

extern void func_001070E0(MATRIX3 *out, float angle);
extern void func_001099B0(float *o, float *a, float *b);

void func_00107C68(float *m, float angle)
{
    MATRIX3 rotation;

    func_001070E0(&rotation, angle);
    func_001099B0(m, m, rotation.m);
}
