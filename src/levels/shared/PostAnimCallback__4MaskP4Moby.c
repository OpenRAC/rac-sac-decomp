/* PostAnimCallback__4MaskP4Moby -- 1260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the mask on the head bone of its moby after the animation: turns the
 * bone matrix as the placement asks, then offsets and scales it.
 */

#define PI 3.14159265f

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct BoneComponent BoneComponent;

typedef struct MaskPlacement {
    int bone;                       /* 0x00 */
    int unk_04;
    int turn;                       /* 0x08 */
    float scale;                    /* 0x0C */
    VEC3 offset;                    /* 0x10 */
} MaskPlacement;

typedef struct Mask {
    char pad_00[0xC];
    MATRIX4 matrix;                 /* 0x0C */
    unsigned char visible;          /* 0x4C */
    MaskPlacement *placement;       /* 0x50 */
} Mask;

extern VEC3 D_L01_002ACD98;
extern float D_L01_0026C5F4;

extern float sqrtf(float x);
extern int ANIM_GetBigHeadBoneIndex__FP4Moby(Moby *moby);
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out, unsigned int bone);
extern float MOBY_GetMeshRadius__FPC4Moby(const Moby *moby);
extern void VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(MATRIX4 *m, float x, float y, float z, float angle);
extern BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby, unsigned int bone);
extern VEC3 GetScale__20APEGDE_BoneComponent(BoneComponent *self);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);

static __inline__ void Normalize(VEC3 *out, const VEC3 *in)
{
    float length = sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);
    float scale = 1.0f / length;

    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ unsigned char NormalizeSafe(VEC3 *out, const VEC3 *in)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale;

    if (square < 9.53674316e-07f) {
        return 0;
    }
    scale = 1.0f / sqrtf(square);
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
    return 1;
}

static __inline__ void Rotate(MATRIX4 *m, const VEC3 *axis, float angle)
{
    VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(m, axis->x, axis->y, axis->z, angle);
}

static __inline__ void Scale(MATRIX4 *m, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, m, scale, scale, scale);
}

void PostAnimCallback__4MaskP4Moby(Mask *self, Moby *moby)
{
    int bone = ANIM_GetBigHeadBoneIndex__FP4Moby(moby);

    if (bone != -1) {
        const VEC3 *offset;
        float scale;
        int turn;
        VEC3 vector;
        VEC3 position;

        MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, &self->matrix, bone);
        if (self->placement != 0) {
            offset = &self->placement->offset;
            turn = self->placement->turn;
            scale = self->placement->scale;
        } else {
            scale = MOBY_GetMeshRadius__FPC4Moby(moby) * 0.45f;
            offset = &D_L01_002ACD98;
            turn = 0;
        }
        if (turn == 1) {
            Normalize(&vector, (VEC3 *)&self->matrix.row[0]);
            Rotate(&self->matrix, &vector, PI / 2.0f);
            Rotate(&self->matrix, (VEC3 *)&self->matrix.row[1], PI / 4.0f);
        } else if (turn == 2) {
            Normalize(&vector, (VEC3 *)&self->matrix.row[1]);
            Rotate(&self->matrix, &vector, PI / 4.0f);
        } else if (turn == 3) {
            if (NormalizeSafe(&vector, (VEC3 *)&self->matrix.row[1])) {
                Rotate(&self->matrix, &vector, PI / 8.0f);
            } else {
                self->visible = 0;
                return;
            }
        } else if (turn == 4) {
            Normalize(&vector, (VEC3 *)&self->matrix.row[2]);
            Rotate(&self->matrix, &vector, PI / 4.0f);
        } else if (turn == 5) {
            Normalize(&vector, (VEC3 *)&self->matrix.row[1]);
            Rotate(&self->matrix, &vector, PI * 0.36f);
            Rotate(&self->matrix, (VEC3 *)&self->matrix.row[2], -PI * 0.15f);
        }
        vector = GetScale__20APEGDE_BoneComponent(ANIM_GetBoneComponents__FPC4MobyUi(moby, bone));
        scale = scale * vector.x * D_L01_0026C5F4;
        position.x = offset->x * scale;
        position.y = offset->y * scale;
        position.z = offset->z * scale;
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&self->matrix.row[3], &self->matrix, &position);
        if (CHEAT_IsActive__FUi(12)) {
            scale *= 5.0f;
        }
        Scale(&self->matrix, scale);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&self->matrix, &self->matrix, &moby->matrix);
        self->visible = 1;
    }
}
