struct LaserBoltBaseConfig;

struct LaserBoltConfig {
    unsigned char reserved_00[4];
    float numerator;
    unsigned char reserved_08[0x24];
    float limit_left;
    float limit_right;
    unsigned char reserved_34[0x78];
    float rate;
};

extern void LASERBOLTBASE_ConfigRefresh__FP20LASERBOLTBASE_Config(struct LaserBoltBaseConfig *config);

void LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(struct LaserBoltConfig *config)
{
    float left, right;

    LASERBOLTBASE_ConfigRefresh__FP20LASERBOLTBASE_Config((struct LaserBoltBaseConfig *)config);
    left = config->limit_left;
    right = config->limit_right;
    config->rate = config->numerator / (((left + right) - __builtin_fabsf(right - left)) * 0.5f);
}
