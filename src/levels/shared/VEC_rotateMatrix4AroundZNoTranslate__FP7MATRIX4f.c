/* VEC_rotateMatrix4AroundZNoTranslate__FP7MATRIX4f -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rotates the matrix around the Z axis and keeps its translation row.
 */

typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
extern void VEC_rotateMatrix4AroundZ__FP7MATRIX4f(MATRIX4 *m, float angle);

static __inline__ void CopyVec4(VEC4 *d, const VEC4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

void VEC_rotateMatrix4AroundZNoTranslate__FP7MATRIX4f(MATRIX4 *m, float angle)
{
    VEC4 saved;

    CopyVec4(&saved, &m->row[3]);
    VEC_rotateMatrix4AroundZ__FP7MATRIX4f(m, angle);
    CopyVec4(&m->row[3], &saved);
}
