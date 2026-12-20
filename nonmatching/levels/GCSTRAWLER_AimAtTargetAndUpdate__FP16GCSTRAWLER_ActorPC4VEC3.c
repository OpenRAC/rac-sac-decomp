/* GCSTRAWLER_AimAtTargetAndUpdate__FP16GCSTRAWLER_ActorPC4VEC3 -- 128 bytes. LEVEL24.REL 0x0DE428 (2 placements).
 *
 * Not a match on an accepted profile. Closest: divpad:-O2 -G0.
 * First difference: body byte 0x8; 9 of 32 words differ.
 * With the gnu-ee-trial-static-arg-save-order compiler of
 * OpenRAC/rac5-sm-decomp (tools/compiler/build_gnu_ee.sh
 * gnu-ee-trial-static-arg-save-order) and the gnu-ee-20261015 preprocessor
 * and assembler, a route this project has not qualified, it links exactly
 * at all 2 placements.
 *
 * Aims the Trawler at the target, then springs its forward direction toward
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
    char pad00[0xAC];          /* 0x000 */
    Vec3 right;                /* 0x0AC */
    Vec3 up;                   /* 0x0B8 */
    Vec3 forward;              /* 0x0C4 */
    char pad0D0[0x294 - 0x0D0];
    Vec3 target_forward;       /* 0x294 */
    char pad2A0[0x2AC - 0x2A0];
    float smoothing;           /* 0x2AC */
} GCSTRAWLER_Actor;

extern char D_L24_003A30A8[];
extern void GCSTRAWLER_AimAtTarget__FP16GCSTRAWLER_ActorPC4VEC3(GCSTRAWLER_Actor *self, Vec3 *target);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);

void GCSTRAWLER_AimAtTargetAndUpdate__FP16GCSTRAWLER_ActorPC4VEC3(GCSTRAWLER_Actor *self, Vec3 *target)
{
    char *basis = D_L24_003A30A8;
    Vec3 *forward = &self->forward;

    GCSTRAWLER_AimAtTarget__FP16GCSTRAWLER_ActorPC4VEC3(self, target);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(forward, &self->smoothing, &self->target_forward, 0.1666666716337204f, 0.8464816808700562f);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&self->right, &self->up, forward, (Vec3 *)(basis + 0xC), &self->right);
}
