/* GU_Fall__FP6SphereP4VEC3fii -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a sphere by a delta (the Y component lowered by dy), resolves the
 * move against the world, and reports whether the contact surface is steep
 * enough to count as ground.
 *
 * Adapted from LEVEL_01 pokitaru/LEVEL_01_013F00.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} GuVec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} GuVec4;

typedef struct {
    float x;                /* 0x00: centre */
    float y;                /* 0x04 */
    float z;                /* 0x08 */
    float radius;           /* 0x0C */
} GuSphere;

typedef struct {
    char pad_00[4];
    float normal_y_04;      /* 0x04: surface normal Y */
    char pad_08[0xC];
    int flag_14;            /* 0x14 */
    char pad_18[0x8];
} GuHit;

extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(void *p0, void *p1, void *p2, void *p3, void *p4, void *hit, void *centre, float radius, int a, int b, int c, unsigned int d, int e);

static __inline__ void GuCopyXYZ(GuSphere *s, const GuVec4 *p)
{
    s->x = p->x;
    s->y = p->y;
    s->z = p->z;
}

int GU_Fall__FP6SphereP4VEC3fii(GuSphere *s, GuVec3 *v, float dy, int a2, int a3)
{
    GuVec4 p0;
    GuHit hit;
    GuVec4 p1;
    GuVec4 p2;
    GuVec4 p3;
    GuVec4 p4;

    v->y = v->y - dy;
    s->x = s->x + v->x;
    s->y = s->y + v->y;
    s->z = s->z + v->z;
    hit.flag_14 = 0;
    if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(&p0, &p1, &p2, &p3, &p4, &hit, s, s->radius, a2, a3, 0, 0, 1)) {
        GuCopyXYZ(s, &p0);
        return 0.9f <= hit.normal_y_04;
    }
    return 0;
}
