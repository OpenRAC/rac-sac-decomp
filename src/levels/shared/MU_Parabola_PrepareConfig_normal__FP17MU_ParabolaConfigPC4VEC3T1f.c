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
    unsigned char *bytes = (unsigned char *)config;
    unsigned int *control;
    struct Vec3 *target_vector;
    struct Vec3 *target_origin;

    config->field_28 = 0;
    control = (unsigned int *)(bytes + 0x28);
    *(float *)(control + 1) = scale;
    target_vector = (struct Vec3 *)(bytes + 0x1C);
    control[2] = 0;
    target_origin = (struct Vec3 *)(bytes + 4);
    config->vector.x = vector->x;
    target_vector->y = vector->y;
    target_vector->z = vector->z;
    config->origin.x = origin->x;
    target_origin->y = origin->y;
    target_origin->z = origin->z;
    return 1;
}
