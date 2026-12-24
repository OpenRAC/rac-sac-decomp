/* func_L01_015448 -- 1508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests an upright cylinder against an oriented box: the corners of the box
 * are brought into the space of the cylinder, a box that lies wholly outside
 * is rejected, and the three faces that look down are tried for the nearest
 * hit.
 * The flag is ignored.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[3];
    VEC4 pos;
} MATRIX4;

typedef struct OrientedBox {
    MATRIX3 axes;     /* 0x00 */
    VEC3 center;      /* 0x24 */
    VEC3 half;        /* 0x30 */
} OrientedBox;

#define NO_HIT 10000.0f

extern void VEC_InvertMat3__FP7MATRIX3PC7MATRIX319HintOrthonormalEnum(MATRIX3 *out, const MATRIX3 *m, int hint);
extern void VEC_MultiplyMatrix3__FP7MATRIX4PC7MATRIX3T1(MATRIX4 *out, const MATRIX3 *a, const MATRIX3 *b);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(VEC3 *out, const MATRIX3 *m, const VEC3 *v, int hint);
extern void VEC_MulMat4Vec3Array__FP4VEC3PC7MATRIX4PC4VEC3i(VEC3 *out, const MATRIX4 *m, const VEC3 *in, int count);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void func_L01_015318(float *best, VEC3 *hit, VEC3 *normal, VEC3 *quad, VEC3 *n, const MATRIX3 *frame,
                            float height, float f13, float radius, float f15, float f16);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

int func_L01_015448(float *dist, VEC3 *point, VEC3 *normal, const OrientedBox *box, const MATRIX3 *frame,
                    int flag, float height, float f13, float radius, float f15, float f16)
{
    VEC3 corner[8];
    MATRIX4 local;
    MATRIX3 inverse;
    VEC3 hit;
    VEC3 n;
    VEC3 quad[4];
    float best;
    int outside;
    unsigned int i;

    Set(&corner[0], -box->half.x, -box->half.y, -box->half.z);
    Set(&corner[1], -box->half.x, -box->half.y, box->half.z);
    Set(&corner[2], -box->half.x, box->half.y, box->half.z);
    Set(&corner[3], -box->half.x, box->half.y, -box->half.z);
    Set(&corner[4], box->half.x, -box->half.y, -box->half.z);
    Set(&corner[5], box->half.x, box->half.y, -box->half.z);
    Set(&corner[6], box->half.x, box->half.y, box->half.z);
    Set(&corner[7], box->half.x, -box->half.y, box->half.z);

    VEC_InvertMat3__FP7MATRIX3PC7MATRIX319HintOrthonormalEnum(&inverse, frame, 0);
    VEC_MultiplyMatrix3__FP7MATRIX4PC7MATRIX3T1(&local, &box->axes, &inverse);
    VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum((VEC3 *)&local.pos, frame, &box->center, 0);
    VEC_MulMat4Vec3Array__FP4VEC3PC7MATRIX4PC4VEC3i(corner, &local, corner, 8);

    outside = 0x3F;
    for (i = 0; i < 8; i++) {
        if (corner[i].x > -radius) {
            outside &= ~0x01;
        }
        if (corner[i].x < radius) {
            outside &= ~0x02;
        }
        if (corner[i].y > -radius) {
            outside &= ~0x04;
        }
        if (corner[i].y < radius) {
            outside &= ~0x08;
        }
        if (corner[i].z > 0.0f) {
            outside &= ~0x10;
        }
        if (corner[i].z < height) {
            outside &= ~0x20;
        }
    }
    if (outside != 0) {
        return 0;
    }

    best = NO_HIT;

    if (local.row[0].z < 0.0f) {
        Set(&n, -local.row[0].x, -local.row[0].y, -local.row[0].z);
        func_L01_015318(&best, &hit, normal, &corner[0], &n, frame, height, f13, radius, f15, f16);
    } else {
        func_L01_015318(&best, &hit, normal, &corner[4], (VEC3 *)&local.row[0], frame, height, f13, radius, f15, f16);
    }

    if (local.row[1].z < 0.0f) {
        quad[0] = corner[0];
        quad[1] = corner[4];
        quad[2] = corner[7];
        quad[3] = corner[1];
        Set(&n, -local.row[1].x, -local.row[1].y, -local.row[1].z);
        func_L01_015318(&best, &hit, normal, quad, &n, frame, height, f13, radius, f15, f16);
    } else {
        quad[0] = corner[2];
        quad[1] = corner[6];
        quad[2] = corner[5];
        quad[3] = corner[3];
        func_L01_015318(&best, &hit, normal, quad, (VEC3 *)&local.row[1], frame, height, f13, radius, f15, f16);
    }

    if (local.row[2].z < 0.0f) {
        quad[0] = corner[0];
        quad[1] = corner[3];
        quad[2] = corner[5];
        quad[3] = corner[4];
        Set(&n, -local.row[2].x, -local.row[2].y, -local.row[2].z);
        func_L01_015318(&best, &hit, normal, quad, &n, frame, height, f13, radius, f15, f16);
    } else {
        quad[0] = corner[2];
        quad[1] = corner[1];
        quad[2] = corner[7];
        quad[3] = corner[6];
        func_L01_015318(&best, &hit, normal, quad, (VEC3 *)&local.row[2], frame, height, f13, radius, f15, f16);
    }

    if (best == NO_HIT) {
        return 0;
    }
    *dist = best;
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(point, frame, &hit);
    return 1;
}
