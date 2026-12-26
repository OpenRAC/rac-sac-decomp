/* HenchbotDynamite_PostAnimCallback__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the sparks of the fuse at the end of the dynamite stick: the emitter is moved to the
 * place of the bone of the fuse and gives two sparks.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct STREAK_SphereEmitter {
    VEC3 pos;                       /* 0x00 */
} STREAK_SphereEmitter;

extern int D_L11_00284928;
extern STREAK_SphereEmitter D_L11_00284930;
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int system, const STREAK_SphereEmitter *emitter, int count, float age, float step);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void HenchbotDynamite_PostAnimCallback__FP4Moby(Moby *moby)
{
    VEC3 pos;

    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, 3, 1, 0);
    Copy(&D_L11_00284930.pos, &pos);
    EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L11_00284928, &D_L11_00284930, 2, 0.0f, 0.0f);
}
