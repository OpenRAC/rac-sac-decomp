/* MOBY_SkinnedModelTagGetWorldPos__FPC4MobyPC20MOBY_SkinnedModelTagP4VEC3 -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the world position of a tag on a skinned model: the weighted sum of
 * the positions of its two bones, doubled and taken through the moby matrix.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct TagBone {
    unsigned int bone;              /* 0x00 */
    float weight;                   /* 0x04 */
} TagBone;

typedef struct MOBY_SkinnedModelTag {
    char pad_00[0xC];
    TagBone bones[2];               /* 0x0C */
} MOBY_SkinnedModelTag;

extern VEC3 g_zeroVec3;

extern void MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(const Moby *moby, VEC3 *out, unsigned int bone);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    SetVec3(out, a->x + b->x * scale, a->y + b->y * scale, a->z + b->z * scale);
}

static __inline__ void ScaleVec3(VEC3 *out, const VEC3 *a, float scale)
{
    SetVec3(out, a->x * scale, a->y * scale, a->z * scale);
}

void MOBY_SkinnedModelTagGetWorldPos__FPC4MobyPC20MOBY_SkinnedModelTagP4VEC3(const Moby *self, const MOBY_SkinnedModelTag *tag, VEC3 *out)
{
    int i;

    *out = g_zeroVec3;
    for (i = 0; i < 2; i++) {
        VEC3 pos = g_zeroVec3;
        unsigned int bone = tag->bones[i].bone;
        float weight = tag->bones[i].weight;

        MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(self, &pos, bone);
        AddScaled(out, out, &pos, weight);
    }
    ScaleVec3(out, out, 2.0f);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(out, &self->matrix, out);
}
