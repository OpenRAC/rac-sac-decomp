/* GU_GetDamageDir__FP4VEC3PC7MATRIX4PC4VEC4T2P4Moby -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the horizontal direction of a hit: the reverse of the given direction,
 * else the way to the given position, else the way to the other object, else
 * the direction stored in the third row of the matrix.
 * The y component written in the first three cases is overwritten by the final
 * zero, as in the retail code.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_0146C0.c.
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

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;
} Moby;

extern float sqrtf(float x);

static __inline__ void Sub3(VEC3 *d, const VEC4 *a, const VEC4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void NormXZ(VEC3 *v)
{
    float len2;
    float one = 1.0f;
    float len;

    len2 = v->x * v->x + v->z * v->z;
    if (len2 < 9.5367431640625e-7f) {
        return;
    }
    len = sqrtf(len2);
    len2 = one / len;
    v->x = len2 * v->x;
    v->z = len2 * v->z;
}

void GU_GetDamageDir__FP4VEC3PC7MATRIX4PC4VEC4T2P4Moby(VEC3 *out, const MATRIX4 *m, const VEC4 *from, const VEC4 *dir, Moby *other)
{
    if (dir != 0) {
        out->x = -dir->x;
        out->y = -dir->y;
        out->z = -dir->z;
    } else if (from != 0) {
        Sub3(out, from, &m->row[3]);
        NormXZ(out);
    } else if (other != 0) {
        Sub3(out, &other->matrix.row[3], &m->row[3]);
        NormXZ(out);
    } else {
        out->x = m->row[2].x;
        out->z = m->row[2].z;
    }
    out->y = 0.0f;
}
