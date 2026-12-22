/* EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3 -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Feeds a charge-up effect: picks a random particle radius, blends the number of particles and the size of
 * the glow with the charge amount, moves the group to the emitter and starts the particles.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);

static __inline__ void VEC_CopyTo(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

typedef struct EnergyEmitterConfig {
    float radiusMin;                        /* 0x00 */
    float radiusMax;                        /* 0x04 */
    float sizeStart;                        /* 0x08 */
    float sizeEnd;                          /* 0x0C */
    unsigned int countStart;                /* 0x10 */
    unsigned int countEnd;                  /* 0x14 */
} EnergyEmitterConfig;

typedef struct EnergyChargeGroup {
    char pad_00[0x14];
    VEC3 pos;                               /* 0x14 */
    float size;                             /* 0x20 */
} EnergyChargeGroup;

extern unsigned int fptoui(float x);
extern void EnergyCharge_Emit__FP17EnergyChargeGroupfUi(EnergyChargeGroup *group, float radius, unsigned int count);

/* The larger of two values, by address. */
static __inline__ const float *Larger(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ float Blend(float from, float to, float amount)
{
    return (to - from) * amount + from;
}

void EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(EnergyChargeGroup *group,
    const EnergyEmitterConfig *config, float charge, const VEC3 *pos)
{
    float radiusMin = *Larger(&config->sizeStart, &config->radiusMin);
    float radiusRange = *Larger(&config->sizeStart, &config->radiusMax) - radiusMin;
    float radius = radiusMin + radiusRange * (rand() * 4.656613e-10f);
    float count = Blend(config->countStart, config->countEnd, charge);

    VEC_CopyTo(&group->pos, pos);
    group->size = (config->sizeEnd - config->sizeStart) * charge + config->sizeStart;
    EnergyCharge_Emit__FP17EnergyChargeGroupfUi(group, radius, fptoui(count));
}
