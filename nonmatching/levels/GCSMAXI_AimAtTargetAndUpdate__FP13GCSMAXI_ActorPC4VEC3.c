/* GCSMAXI_AimAtTargetAndUpdate__FP13GCSMAXI_ActorPC4VEC3 -- 128 bytes. LEVEL24.REL:0x0D1C10 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * 0x0D1C18 (128 bytes linked)
 *
 * Ported from src/levels/15_giant_clank_metalis/LEVEL_15_10D440.c; the two
 * bodies are identical byte for byte.
 *
 * Reopen by recovering the source form of the body: the port keeps the
 * donor's order of the data references and the donor's types, and the retail
 * body differs there.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x3C];
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    char pad60[0xC0 - 0x60];
    Vec3 position;
    char padCC[0x224 - 0xCC];
    Vec3 target_forward;
    char pad230[0x23C - 0x230];
    float smoothing;
} Object;

extern char D_L24_003A30A8[];
extern void GCSMAXI_AimAtTarget__FP13GCSMAXI_ActorPC4VEC3(Object *object, Vec3 *target);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);

void GCSMAXI_AimAtTargetAndUpdate__FP13GCSMAXI_ActorPC4VEC3(Object *object, Vec3 *target)
{
    char *basis = D_L24_003A30A8;
    Vec3 *forward = &object->forward;

    GCSMAXI_AimAtTarget__FP13GCSMAXI_ActorPC4VEC3(object, target);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(forward, &object->smoothing, &object->target_forward, 0.1666666716337204f, 0.8464816808700562f);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&object->right, &object->up, forward, (Vec3 *)(basis + 0xC), &object->right);
}
