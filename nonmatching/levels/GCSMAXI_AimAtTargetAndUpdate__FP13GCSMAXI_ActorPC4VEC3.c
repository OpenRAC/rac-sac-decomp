/* GCSMAXI_AimAtTargetAndUpdate__FP13GCSMAXI_ActorPC4VEC3 -- 128 bytes. LEVEL24.REL 0x0D1C10 (2 placements).
 *
 * Not a match on an accepted profile. Closest: divpad:-O2 -G0.
 * First difference: body byte 0x8; 9 of 32 words differ.
 * With the gnu-ee-trial-static-arg-save-order compiler of
 * OpenRAC/rac5-sm-decomp (tools/compiler/build_gnu_ee.sh
 * gnu-ee-trial-static-arg-save-order) and the gnu-ee-20261015 preprocessor
 * and assembler, a route this project has not qualified, it links exactly
 * at all 2 placements.
 *
 * Aims the Maxi at the target, then springs its forward direction toward
 * the target direction and refreshes its right and up vectors.
 *
 * Adapted from rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_10D440.c.
 *
 * Reopen when that route is qualified for these bodies (a measured cause
 * and a regression control over the proved bodies), or with a source form
 * that links exactly on an accepted profile.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x3C];      /* 0x00 */
    Vec3 right;            /* 0x3C */
    Vec3 up;               /* 0x48 */
    Vec3 forward;          /* 0x54 */
    char pad60[0xC0 - 0x60];
    Vec3 position;         /* 0xC0 */
    char padCC[0x224 - 0xCC];
    Vec3 target_forward;   /* 0x224 */
    char pad230[0x23C - 0x230];
    float smoothing;       /* 0x23C */
} GCSMAXI_Actor;

extern char D_L24_003A30A8[];
extern void GCSMAXI_AimAtTarget__FP13GCSMAXI_ActorPC4VEC3(GCSMAXI_Actor *self, Vec3 *target);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);

void GCSMAXI_AimAtTargetAndUpdate__FP13GCSMAXI_ActorPC4VEC3(GCSMAXI_Actor *self, Vec3 *target)
{
    Vec3 *basis = (Vec3 *)D_L24_003A30A8;
    Vec3 *forward;

    GCSMAXI_AimAtTarget__FP13GCSMAXI_ActorPC4VEC3(self, target);
    forward = &self->forward;
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(forward, &self->smoothing, &self->target_forward, 0.1666666716337204f, 0.8464816808700562f);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&self->right, &self->up, forward, (Vec3 *)((char *)basis + 0xC), &self->right);
}
