/* FE.REL 0x054430, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x054430 (68 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Vec3 {
    float x, y, z;
};

struct ParabolaConfig {
    unsigned char prefix[4];
    struct Vec3 origin;
    unsigned char reserved[12];
    struct Vec3 vector;
    unsigned int field_28;
    float scale;
    unsigned int field_30;
};

int MU_Parabola_PrepareConfig_normal__FP17MU_ParabolaConfigPC4VEC3T1f(
    struct ParabolaConfig *config, const struct Vec3 *origin,
    const struct Vec3 *vector, float scale)
{
    config->field_28 = 0;
    config->scale = scale;
    config->field_30 = 0;
    config->vector.x = vector->x;
    config->vector.y = vector->y;
    config->vector.z = vector->z;
    config->origin.x = origin->x;
    config->origin.y = origin->y;
    config->origin.z = origin->z;
    return 1;
}
