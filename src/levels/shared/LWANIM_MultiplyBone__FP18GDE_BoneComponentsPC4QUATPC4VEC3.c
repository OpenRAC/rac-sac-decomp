/* LWANIM_MultiplyBone__FP18GDE_BoneComponentsPC4QUATPC4VEC3 -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rotates a bone and moves it by an offset given in the bone's own space.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;

typedef struct GDE_BoneComponents {
    QUAT rot;                               /* 0x00 */
    VEC3 scale;                             /* 0x10 */
    char pad_1C[4];
    VEC3 pos;                               /* 0x20 */
} GDE_BoneComponents;

extern void Quat_Multiply__FP4QUATPC4QUATT1(QUAT *out, const QUAT *a, const QUAT *b);
extern void Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3(VEC3 *out, const QUAT *q, const VEC3 *v);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void MulAdd(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *c)
{
    Set(out, a->x + b->x * c->x, a->y + b->y * c->y, a->z + b->z * c->z);
}

void LWANIM_MultiplyBone__FP18GDE_BoneComponentsPC4QUATPC4VEC3(
    GDE_BoneComponents *bone, const QUAT *rot, const VEC3 *offset)
{
    VEC3 move;

    Quat_Multiply__FP4QUATPC4QUATT1(&bone->rot, &bone->rot, rot);
    Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3(&move, &bone->rot, offset);
    MulAdd(&bone->pos, &bone->pos, &bone->scale, &move);
}
