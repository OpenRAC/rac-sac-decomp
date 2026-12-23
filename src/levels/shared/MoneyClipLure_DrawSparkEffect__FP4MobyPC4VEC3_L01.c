/* MoneyClipLure_DrawSparkEffect__FP4MobyPC4VEC3 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a burst of sparks at the given position, except for two moby types that
 * do not use the effect.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct STREAK_SphereEmitter {
    VEC3 center;
} STREAK_SphereEmitter;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id; /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type; /* 0x40 */
} Moby;

extern STREAK_SphereEmitter D_L01_0026C6D0;
extern int D_L01_0026C6CC;
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int system, const STREAK_SphereEmitter *emitter,
                                                         int count, float a, float b);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void MoneyClipLure_DrawSparkEffect__FP4MobyPC4VEC3(Moby *self, const VEC3 *pos)
{
    if (self->type->id != 0xD1054DAD && self->type->id != 0xFD30C5D1) {
        CopyVec3(&D_L01_0026C6D0.center, pos);
        EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L01_0026C6CC, &D_L01_0026C6D0, 12, 0.0f, 0.0f);
    }
}
