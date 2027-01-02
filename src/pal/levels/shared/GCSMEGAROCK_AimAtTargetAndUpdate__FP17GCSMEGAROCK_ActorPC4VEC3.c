/* GCSMEGAROCK_AimAtTargetAndUpdate__FP17GCSMEGAROCK_ActorPC4VEC3 -- 128 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Aims the mega rock at a target, turns its look direction towards the aim with a damped
 * spring and rebuilds the look axes from it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCSMEGAROCK_Actor {
    char pad_00[0x1A8];
    VEC3 left;                  /* 0x1A8 */
    VEC3 up;                    /* 0x1B4 */
    VEC3 look;                  /* 0x1C0 */
    char pad_1CC[0x394 - 0x1CC];
    VEC3 lookTarget;            /* 0x394 */
    char pad_3A0[0x3AC - 0x3A0];
    float lookSpeed;            /* 0x3AC */
} GCSMEGAROCK_Actor;

extern MATRIX43 D_L24_003A30A8;

extern void GCSMEGAROCK_AimAtTarget__FP17GCSMEGAROCK_ActorPC4VEC3(GCSMEGAROCK_Actor *self, const VEC3 *target);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *dir, float *speed, const VEC3 *target, float dt, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *look, const VEC3 *worldUp, const VEC3 *worldLeft);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetLook(GCSMEGAROCK_Actor *self, const VEC3 *look, const VEC3 *upHint, const VEC3 *fallback)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&self->left, &self->up, look, upHint, fallback);
    VEC_Copy(&self->look, look);
}

void GCSMEGAROCK_AimAtTargetAndUpdate__FP17GCSMEGAROCK_ActorPC4VEC3(GCSMEGAROCK_Actor *self, const VEC3 *target)
{
    const MATRIX43 *frame = &D_L24_003A30A8;

    GCSMEGAROCK_AimAtTarget__FP17GCSMEGAROCK_ActorPC4VEC3(self, target);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&self->look, &self->lookSpeed, &self->lookTarget, 1.0f / 50.0f, 0.983470023f);
    SetLook(self, &self->look, &frame->row[1], &self->left);
}
