/* func_00107CA0 -- 112 bytes.
 *
 * A function of the boot executable at 0x00107CA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies a 4 by 4 matrix in place by a rotation about the Z axis, by an
 * angle in radians, and then puts the saved translation row back.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

extern void func_00107BC0(MATRIX4 *m, float angle);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void func_00107CA0(MATRIX4 *m, float angle)
{
    VEC4 position;

    CopyVec4(&position, &m->row[3]);
    func_00107BC0(m, angle);
    CopyVec4(&m->row[3], &position);
}
