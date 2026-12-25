/* PostAnimCallback__14HoloMonocleAimP4Moby -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the aimed point and the weak points of the monocle's target from its
 * posed bones and queues the drawing of the monocle's display.
 * The result of the registration is dropped.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct WeakPoint {
    unsigned int bone;              /* 0x00 */
    VEC3 offset;                    /* 0x04 */
    char pad_10[0x14];
} WeakPoint;

typedef struct MonocleEnemyInfo {
    char pad_000[0x20];
    VEC3 aimOffset;                 /* 0x020 */
    char pad_02C[4];
    unsigned int aimBone;           /* 0x030 */
    char pad_034[0x18];
    WeakPoint weakPoints[8];        /* 0x04C */
    char pad_16C[0x14];
} MonocleEnemyInfo;

typedef struct MonocleState {
    char pad_00[0xC];
    struct Moby *target;            /* 0x0C */
    VEC3 targetPos;                 /* 0x10 */
    VEC3 weakPos[8];                /* 0x1C */
    unsigned char weakVisible[8];   /* 0x7C */
    char pad_84[0x64];
    int enemyIndex;                 /* 0xE8 */
} MonocleState;

typedef struct Moby {
    char pad_00[0x58];
    MonocleState *state;            /* 0x58 */
} Moby;

typedef struct HoloMonocleAim {
    char pad_00[0xC];
    Moby *owner;                    /* 0x0C */
} HoloMonocleAim;

struct tCALLBACKQUEUE_DATA;

extern const MonocleEnemyInfo D_L01_003ACEB8[32];
extern struct tCALLBACKQUEUE_DATA HUD_CallbackQuePostRender;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void HoloMonocle_MeatAndPotatoes__FPv(void *data);
extern int CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(struct tCALLBACKQUEUE_DATA *queue, void (*callback)(void *), void *data);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void PostAnimCallback__14HoloMonocleAimP4Moby(HoloMonocleAim *self, Moby *moby)
{
    MonocleState *state = self->owner->state;

    if (state->target != 0) {
        const MonocleEnemyInfo *info = &D_L01_003ACEB8[state->enemyIndex];
        MATRIX4 bone;
        VEC3 aimed;
        VEC3 weak;
        unsigned int i;

        if (info->aimBone != 0) {
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(state->target, &bone, info->aimBone, 1, 0);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&aimed, &bone, &info->aimOffset);
            CopyVector(&state->targetPos, &aimed);
        }
        for (i = 0; i < 8; i++) {
            if (info->weakPoints[i].bone != 0) {
                MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(state->target, &bone, info->weakPoints[i].bone, 1, 0);
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&weak, &bone, &info->weakPoints[i].offset);
                CopyVector(&state->weakPos[i], &weak);
                state->weakVisible[i] = 1;
            }
        }
        CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(&HUD_CallbackQuePostRender, HoloMonocle_MeatAndPotatoes__FPv, self->owner);
    }
}
