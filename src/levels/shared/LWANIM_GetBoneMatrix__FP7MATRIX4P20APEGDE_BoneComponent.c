/* LWANIM_GetBoneMatrix__FP7MATRIX4P20APEGDE_BoneComponent -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the matrix of a bone from its rotation, scale and position.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct APEGDE_BoneComponent {
    char pad_00[0x14];
    VEC3 pos;                               /* 0x14 */
    QUAT rot;                               /* 0x20 */
    VEC3 scale;                             /* 0x30 */
} APEGDE_BoneComponent;

extern void Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(MATRIX4 *m, const QUAT *q);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);

static __inline__ void ScaleMatrix(MATRIX4 *m, const VEC3 *scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, m, scale->x, scale->y, scale->z);
}

static __inline__ void SetPosition(MATRIX4 *m, float x, float y, float z)
{
    m->pos.x = x;
    m->pos.y = y;
    m->pos.z = z;
}

static __inline__ void TranslateMatrix(MATRIX4 *m, const VEC3 *offset)
{
    SetPosition(m, m->pos.x + offset->x, m->pos.y + offset->y, m->pos.z + offset->z);
}

void LWANIM_GetBoneMatrix__FP7MATRIX4P20APEGDE_BoneComponent(MATRIX4 *m, APEGDE_BoneComponent *bone)
{
    Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(m, &bone->rot);
    ScaleMatrix(m, &bone->scale);
    TranslateMatrix(m, &bone->pos);
}
