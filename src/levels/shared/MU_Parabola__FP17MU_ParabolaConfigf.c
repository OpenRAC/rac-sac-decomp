/* MU_Parabola__FP17MU_ParabolaConfigf -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Evaluates a ballistic path at the given time: stores the position and the
 * velocity in the configuration and returns the position.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct MU_ParabolaConfig {
    int unk_00;
    VEC3 start;                             /* 0x04 */
    char pad_10[0xC];
    VEC3 startVelocity;                     /* 0x1C */
    VEC3 acceleration;                      /* 0x28 */
    VEC3 velocity;                          /* 0x34 */
    VEC3 position;                          /* 0x40 */
} MU_ParabolaConfig;

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

VEC3 *MU_Parabola__FP17MU_ParabolaConfigf(MU_ParabolaConfig *config, float t)
{
    Copy(&config->position, &config->start);
    AddScaled(&config->position, &config->position, &config->startVelocity, t);
    AddScaled(&config->position, &config->position, &config->acceleration, t * t * 0.5f);
    AddScaled(&config->velocity, &config->startVelocity, &config->acceleration, t);
    return &config->position;
}
