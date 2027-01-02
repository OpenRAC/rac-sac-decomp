/* GCSMAXI_AimAtTargetAndUpdate__FP13GCSMAXI_ActorPC4VEC3 -- 128 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Aims the maxi at a target, turns its look direction towards the aim with a damped
 * spring and rebuilds the look axes from it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCSMAXI_Actor {
    char pad_00[0x3C];
    VEC3 left;                  /* 0x3C */
    VEC3 up;                    /* 0x48 */
    VEC3 look;                  /* 0x54 */
    char pad_60[0x224 - 0x60];
    VEC3 lookTarget;            /* 0x224 */
    char pad_230[0x23C - 0x230];
    float lookSpeed;            /* 0x23C */
} GCSMAXI_Actor;

extern MATRIX43 D_L24_003A30A8;

extern void GCSMAXI_AimAtTarget__FP13GCSMAXI_ActorPC4VEC3(GCSMAXI_Actor *self, const VEC3 *target);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *dir, float *speed, const VEC3 *target, float dt, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *look, const VEC3 *worldUp, const VEC3 *worldLeft);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetLook(GCSMAXI_Actor *self, const VEC3 *look, const VEC3 *upHint, const VEC3 *fallback)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&self->left, &self->up, look, upHint, fallback);
    VEC_Copy(&self->look, look);
}

void GCSMAXI_AimAtTargetAndUpdate__FP13GCSMAXI_ActorPC4VEC3(GCSMAXI_Actor *self, const VEC3 *target)
{
    const MATRIX43 *frame = &D_L24_003A30A8;

    GCSMAXI_AimAtTarget__FP13GCSMAXI_ActorPC4VEC3(self, target);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&self->look, &self->lookSpeed, &self->lookTarget, 5.0f * (1.0f / 25.0f), 0.846481681f);
    SetLook(self, &self->look, &frame->row[1], &self->left);
}
