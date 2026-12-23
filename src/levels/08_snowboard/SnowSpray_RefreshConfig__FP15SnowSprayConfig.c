/* SnowSpray_RefreshConfig__FP15SnowSprayConfig -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the spray and clump particle configurations of a snow spray.
 */

typedef struct SnowSprayConfig {
    char pad_00[0x30];
    void *spray;                    /* 0x30 */
    void *clump;                    /* 0x34 */
} SnowSprayConfig;

extern unsigned int D_L08_00321C6C;
extern unsigned int D_L08_00321C70;
extern void GENPAR_SnowboardSprayRefreshConfig__FP27GENPAR_SnowboardSprayConfigUi(void *config, unsigned int material);
extern void GENPAR_SnowboardClumpRefreshConfig__FP27GENPAR_SnowboardClumpConfigUi(void *config, unsigned int material);

void SnowSpray_RefreshConfig__FP15SnowSprayConfig(SnowSprayConfig *config)
{
    GENPAR_SnowboardSprayRefreshConfig__FP27GENPAR_SnowboardSprayConfigUi(config->spray, D_L08_00321C6C);
    GENPAR_SnowboardClumpRefreshConfig__FP27GENPAR_SnowboardClumpConfigUi(config->clump, D_L08_00321C70);
}
