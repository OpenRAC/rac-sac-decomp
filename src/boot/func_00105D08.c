/* func_00105D08 -- 368 bytes.
 *
 * A function of the boot executable at 0x00105D08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes a matrix whose rotation lies between those of two matrices and whose
 * position is that of the first one. Below a factor of 1 it converts both
 * rotations to quaternions, interpolates them and converts the result back;
 * from 1 on it copies the first three rows of the second matrix. The position
 * is saved first, so the output may be one of the sources. The three
 * quaternions start as the identity, although each is then written in full by
 * a call.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1232B8.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} QUAT;

typedef struct {
    float m[12];
} ROTATION;

typedef struct {
    ROTATION rotation;
    VEC3 position;
    float w;
} MATRIX4;

extern void func_00105508(void *argument1, void *argument2);
extern void func_001051A0(QUAT *out, const QUAT *a, const QUAT *b, float t);
extern void func_00105398(MATRIX4 *m, const QUAT *q);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

void func_00105D08(MATRIX4 *out, MATRIX4 *from, MATRIX4 *to, float t)
{
    VEC3 position;

    CopyVec3(&position, &from->position);
    if (t < 1.0f) {
        QUAT a;
        QUAT b;
        QUAT q;

        SetIdentity(&a);
        SetIdentity(&b);
        SetIdentity(&q);
        func_00105508(&a, from);
        func_00105508(&b, to);
        func_001051A0(&q, &a, &b, t);
        func_00105398(out, &q);
    } else {
        out->rotation = to->rotation;
    }
    CopyVec3(&out->position, &position);
}
