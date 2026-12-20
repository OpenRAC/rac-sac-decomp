/* LASERBOLTQWARK_ConfigRefresh__FP21LASERBOLTQWARK_Config -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the base laser bolt config, recomputes the rate from the
 * numerator and the limit span, then refreshes the attached smoke ring config.
 *
 * Adapted from rac-sac-decomp src/levels/shared/LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config.c.
 */

struct LaserBoltBaseConfig;

struct LaserBoltConfig {
    unsigned char reserved_00[4];
    float numerator;               /* 0x04 */
    unsigned char reserved_08[0x24];
    float limit_left;              /* 0x2C */
    float limit_right;             /* 0x30 */
    unsigned char reserved_34[0x90];
    void *smoke_ring;              /* 0xC4 */
    unsigned char reserved_C8[0x24];
    float rate;                    /* 0xEC */
};

extern void LASERBOLTBASE_ConfigRefresh__FP20LASERBOLTBASE_Config(struct LaserBoltBaseConfig *config);
extern void GENPAR_QwarkBlasterSmokeRingRefreshConfig__FP34GENPAR_QwarkBlasterSmokeRingConfigUi(
    void *config, unsigned int flag);

void LASERBOLTQWARK_ConfigRefresh__FP21LASERBOLTQWARK_Config(struct LaserBoltConfig *config)
{
    float left, right;

    LASERBOLTBASE_ConfigRefresh__FP20LASERBOLTBASE_Config((struct LaserBoltBaseConfig *)config);
    left = config->limit_left;
    right = config->limit_right;
    config->rate = config->numerator / (((left + right) + __builtin_fabsf(right - left)) * 0.5f);
    GENPAR_QwarkBlasterSmokeRingRefreshConfig__FP34GENPAR_QwarkBlasterSmokeRingConfigUi(
        config->smoke_ring, 0);
}
