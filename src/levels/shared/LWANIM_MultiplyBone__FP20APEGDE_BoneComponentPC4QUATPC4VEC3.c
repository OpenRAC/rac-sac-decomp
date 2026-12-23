/* LWANIM_MultiplyBone__FP20APEGDE_BoneComponentPC4QUATPC4VEC3 -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rotates a bone and moves it by an offset given in the bone's own space.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;

typedef struct APEGDE_BoneComponent {
    char pad_00[0x14];
    VEC3 pos;                               /* 0x14 */
    QUAT rot;                               /* 0x20 */
    VEC3 scale;                             /* 0x30 */
} APEGDE_BoneComponent;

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

void LWANIM_MultiplyBone__FP20APEGDE_BoneComponentPC4QUATPC4VEC3(
    APEGDE_BoneComponent *bone, const QUAT *rot, const VEC3 *offset)
{
    VEC3 move;

    Quat_Multiply__FP4QUATPC4QUATT1(&bone->rot, &bone->rot, rot);
    Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3(&move, &bone->rot, offset);
    MulAdd(&bone->pos, &bone->pos, &bone->scale, &move);
}
