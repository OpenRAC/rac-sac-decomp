/* DamPlaneGas_Update__FP4Mobyf -- 600 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sprays a short column of pesticide when the cloud appears, damages every
 * moby inside the cloud while it is active and destroys it after two seconds.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MobyType {
    char pad_00[0x20];
    int damageable;             /* 0x20 */
    char pad_24[0x28];
    unsigned short instanceCount; /* 0x4C */
} MobyType;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC3 pos;                   /* 0x30 */
    float field_3C;
    MobyType *type;             /* 0x40 */
    char pad_44[0x2C];
    float age;                  /* 0x70 */
} Moby;

typedef struct PESTICIDE_ConeUpEmitter {
    VEC3 pos;                   /* 0x00 */
    float spread;               /* 0x0C */
    float speed;                /* 0x10 */
    const float *step;          /* 0x14 */
} PESTICIDE_ConeUpEmitter;

extern const float D_L27_00340FD4;
extern float D_L27_00340FD8;
extern unsigned int D_L27_00340FD0;
extern int D_L27_0020BA48;
extern VEC3 D_L27_00242A20;

extern void *memset(void *dst, int value, u32 size);
extern void EmitParticles__FiPC23PESTICIDE_ConeUpEmitteriff(int system, const PESTICIDE_ConeUpEmitter *emitter,
                                                            int count, float time, float timeStep);
extern int MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(Moby **out, int max, const VEC3 *center, const VEC3 *extent,
                                                           int formFlags, int typeFlags, int ignoreFlags);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int source, unsigned int kind,
                                                        VEC3 *direction, VEC3 *position, Moby *attacker);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CopyVector(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void DamPlaneGas_Update__FP4Mobyf(Moby *moby, float dt)
{
    moby->age += 1.0f / 25.0f;

    if (moby->age <= 0.15f) {
        PESTICIDE_ConeUpEmitter emitter;
        u32 i;

        CopyVector(&emitter.pos, &moby->pos);
        emitter.pos.z -= D_L27_00242A20.z + D_L27_00340FD4 * 0.5f;
        emitter.speed = 5.0f;
        emitter.step = &D_L27_00340FD8;
        emitter.spread = 0.93f;
        for (i = 0; i < 4; i++) {
            emitter.pos.z += D_L27_00340FD4;
            EmitParticles__FiPC23PESTICIDE_ConeUpEmitteriff(D_L27_0020BA48, &emitter, 1, 0.0f, 0.0f);
        }
    }

    if (moby->age >= 0.5f && moby->age <= 2.0f) {
        Moby *found[32];
        u32 count;
        u32 i;

        memset(found, 0, sizeof(found));
        count = MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(found, 32, &moby->pos, &D_L27_00242A20, 0x29, 1, 2);
        for (i = 0; i < count; i++) {
            if (found[i]->type->damageable != 0) {
                ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(found[i], 0x698A6C2C, 0x64E6CD25,
                                                             (VEC3 *)&moby->forward, &moby->pos, moby);
            }
        }
    }

    if (moby->age >= 2.0f) {
        if (moby->type->instanceCount == 1) {
            if (SOUND_IsHandleValid__FUi(D_L27_00340FD0)) {
                SOUND_StopPositionalSound__FUib(D_L27_00340FD0, 0);
            }
        }
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
