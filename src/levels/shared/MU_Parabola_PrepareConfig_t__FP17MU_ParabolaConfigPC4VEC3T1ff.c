/* MU_Parabola_PrepareConfig_t__FP17MU_ParabolaConfigPC4VEC3T1ff -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills in the parabola that goes from start to end in the given time under a
 * vertical acceleration. The velocity is built in a local vector and then copied.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MU_ParabolaConfig {
    float duration;    /* 0x00 */
    VEC3 start;        /* 0x04 */
    VEC3 end;          /* 0x10 */
    VEC3 velocity;     /* 0x1C */
    VEC3 acceleration; /* 0x28 */
} MU_ParabolaConfig;

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

int MU_Parabola_PrepareConfig_t__FP17MU_ParabolaConfigPC4VEC3T1ff(
    MU_ParabolaConfig *config, const VEC3 *start, const VEC3 *end,
    float duration, float gravity)
{
    VEC3 velocity;
    float rate;

    Copy(&config->start, start);
    Copy(&config->end, end);
    config->duration = duration;
    Set(&config->acceleration, 0.0f, gravity, 0.0f);
    rate = 1.0f / config->duration;
    velocity.x = (end->x - start->x) * rate;
    velocity.z = (end->z - start->z) * rate;
    velocity.y = (end->y - start->y) * rate - gravity * config->duration * 0.5f;
    Copy(&config->velocity, &velocity);
    return 1;
}
