/* ConstructCapsuleInternal__FP7CapsulePC4VEC3T1ff -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a capsule: both end points, the vector between them and the two sizes.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Capsule {
    VEC3 start;                             /* 0x00 */
    VEC3 end;                               /* 0x0C */
    VEC3 axis;                              /* 0x18 */
    float f24;                              /* 0x24 */
    float f28;                              /* 0x28 */
} Capsule;

static __inline__ void CopyVec3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void SubVec3(VEC3 *d, const VEC3 *a, const VEC3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

void ConstructCapsuleInternal__FP7CapsulePC4VEC3T1ff(Capsule *capsule, const VEC3 *start, const VEC3 *end, float a, float b)
{
    CopyVec3(&capsule->start, start);
    CopyVec3(&capsule->end, end);
    SubVec3(&capsule->axis, &capsule->end, &capsule->start);
    capsule->f24 = a;
    capsule->f28 = b;
}
