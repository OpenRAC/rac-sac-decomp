/* BoatSpray_RefreshConfig__FP15BoatSprayConfig -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the particle settings of the boat spray.
 */

typedef struct BoatSprayConfig {
    char pad_00[0x20];
    void *particles;                /* 0x20 */
} BoatSprayConfig;

extern unsigned int D_L17_0032D148;
extern void GENPAR_BoatSprayRefreshConfig__FP22GENPAR_BoatSprayConfigUi(void *config,
    unsigned int unused);

void BoatSpray_RefreshConfig__FP15BoatSprayConfig(BoatSprayConfig *config)
{
    GENPAR_BoatSprayRefreshConfig__FP22GENPAR_BoatSprayConfigUi(config->particles, D_L17_0032D148);
}
