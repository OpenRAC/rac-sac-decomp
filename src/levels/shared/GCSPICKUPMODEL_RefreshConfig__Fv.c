/* GCSPICKUPMODEL_RefreshConfig__Fv -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies the current configuration to the troupes of both pickup models.
 */

typedef struct PickupModelConfig {
    char pad_00[0x1C];
} PickupModelConfig;

typedef struct GCSPickupModelEntry {
    int form;                               /* 0x00 */
    PickupModelConfig config;               /* 0x04 */
} GCSPickupModelEntry;

typedef struct PickupTroupe {
    char pad_00[0x3C];
} PickupTroupe;

extern GCSPickupModelEntry D_L24_00226B20[2];
extern PickupTroupe g_gcspickupmodel[2];
extern void GCSPICKUPMODEL_RefreshTroupe__FP21GCSPICKUPMODEL_TroupePC21GCSPICKUPMODEL_Config(PickupTroupe *troupe, const PickupModelConfig *config);

void GCSPICKUPMODEL_RefreshConfig__Fv(void)
{
    int i;

    for (i = 0; i != 2; i++) {
        GCSPickupModelEntry *entry = &D_L24_00226B20[i];

        GCSPICKUPMODEL_RefreshTroupe__FP21GCSPICKUPMODEL_TroupePC21GCSPICKUPMODEL_Config(&g_gcspickupmodel[i], &entry->config);
    }
}
