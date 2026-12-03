typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct { Vec4 v[4]; } Dst;
typedef struct { Vec3 v[4]; } Src;

void func_00106AC0(Dst *d, Src *s)
{
    const Vec3 *s0 = &s->v[0], *s1 = &s->v[1], *s2 = &s->v[2], *s3 = &s->v[3];
    Vec4 *d0 = &d->v[0], *d1 = &d->v[1], *d2 = &d->v[2], *d3 = &d->v[3];

    d0->x = s0->x; d0->y = s0->y; d0->z = s0->z; d0->w = 0.0f;
    d1->x = s1->x; d1->y = s1->y; d1->z = s1->z; d1->w = 0.0f;
    d2->x = s2->x; d2->y = s2->y; d2->z = s2->z; d2->w = 0.0f;
    d3->x = s3->x; d3->y = s3->y; d3->z = s3->z; d3->w = 1.0f;
}
