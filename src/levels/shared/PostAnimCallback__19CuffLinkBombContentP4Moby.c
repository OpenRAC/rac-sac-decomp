/* PostAnimCallback__19CuffLinkBombContentP4Moby -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the bomb is in mode 3, places it on its bone of the given moby and turns
 * it to the bone's direction. In the other modes only the attachment point is
 * refreshed.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct QUAT { float x, y, z, w; } QUAT;

typedef struct CuffLinkBombConfig {
    unsigned int bone;          /* 0x00 */
    VEC3 normal;                /* 0x04 */
    VEC3 offset;                /* 0x10 */
} CuffLinkBombConfig;

typedef struct CuffLinkBombState {
    char pad_00[0x58];
    QUAT rotation;              /* 0x58 */
    char pad_68[0xC4];
    VEC3 right;                 /* 0x12C */
    VEC3 up;                    /* 0x138 */
    VEC3 forward;               /* 0x144 */
} CuffLinkBombState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x09];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    CuffLinkBombState *state;   /* 0x58 */
} Moby;

typedef struct CuffLinkBombContent {
    char pad_00[0x0C];
    Moby *bomb;                 /* 0x0C */
    char pad_10[0x70];
    CuffLinkBombConfig *config; /* 0x80 */
    char pad_84[0x98];
    VEC3 attachPos;             /* 0x11C */
} CuffLinkBombContent;

extern float sqrtf(float x);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int unk_1, int unk_2);
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out, unsigned int bone);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(VEC3 *right, VEC3 *forward, const VEC3 *up, const VEC3 *forwardHint, const VEC3 *rightHint);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *out, const MATRIX3 *in);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ unsigned char Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-07f) {
        return 0;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

static __inline__ void Rotate(VEC3 *out, const MATRIX4 *m, const VEC3 *v)
{
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(out, m, v);
}

static __inline__ void BuildBasis(MATRIX3 *out, const VEC3 *up, const VEC3 *forward, const VEC3 *right)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(&out->row[0], &out->row[2], up, forward, right);
    Copy(&out->row[1], up);
}

void PostAnimCallback__19CuffLinkBombContentP4Moby(CuffLinkBombContent *self, Moby *moby)
{
    CuffLinkBombState *state = self->bomb->state;
    MATRIX4 matrix;

    if (self->bomb->mode == 3) {
        MATRIX4 bone;
        VEC3 normal;
        MATRIX3 basis;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &matrix, self->config->bone, 1, 0);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&self->bomb->pos, &matrix, &self->config->offset);
        MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, &bone, self->config->bone);
        Rotate(&normal, &bone, &self->config->normal);
        if (Normalize(&normal)) {
            BuildBasis(&basis, &normal, &state->forward, &state->right);
            Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&state->rotation, &basis);
        }
    } else {
        MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, &matrix, self->config->bone);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&self->attachPos, &matrix, &self->config->offset);
    }
}
