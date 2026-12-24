/* func_00106A50 -- 108 bytes.
 *
 * A function of the boot executable at 0x00106A50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the three axis rows of a matrix of four three-component rows and
 * clears the fourth row, the translation.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 v[4]; } Matrix43;

void func_00106A50(Matrix43 *d, Matrix43 *s)
{
    const Vec3 *s0 = &s->v[0], *s1 = &s->v[1], *s2 = &s->v[2];
    Vec3 *d0 = &d->v[0], *d1 = &d->v[1], *d2 = &d->v[2], *d3 = &d->v[3];

    d0->x = s0->x; d0->y = s0->y; d0->z = s0->z;
    d1->x = s1->x; d1->y = s1->y; d1->z = s1->z;
    d2->x = s2->x; d2->y = s2->y; d2->z = s2->z;
    d3->x = 0.0f; d3->y = 0.0f; d3->z = 0.0f;
}
