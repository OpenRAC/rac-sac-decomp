/* GU_DamageBreakables__FPC7MATRIX4ffUi -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the breakables around a point placed from the matrix: its position
 * raised by the height offset and pushed half the length along the third row
 * in the horizontal plane; half the length is also the damage radius.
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
    VEC4 r0;    /* 0x00 */
    VEC4 r1;    /* 0x10 */
    VEC4 r2;    /* 0x20 */
    VEC4 r3;    /* 0x30 */
} MATRIX4;

extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);

static __inline__ void Copy3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddScaledXZ(VEC3 *d, const VEC4 *v, float s)
{
    d->x += v->x * s;
    d->z += v->z * s;
}

void GU_DamageBreakables__FPC7MATRIX4ffUi(const MATRIX4 *m, float height, float length,
                                          unsigned int flags)
{
    VEC3 pos;
    float half;

    Copy3(&pos, (const VEC3 *)&m->r3);
    half = length * 0.5f;
    pos.y += height;
    AddScaledXZ(&pos, &m->r2, half);
    GU_DamageBreakables__FPC4VEC3fUi(&pos, half, flags);
}
