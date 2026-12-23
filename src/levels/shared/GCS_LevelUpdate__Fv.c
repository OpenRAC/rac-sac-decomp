/* GCS_LevelUpdate__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the sky layers that belong to the current part of the level.
 */

typedef struct GCS_LevelConfig {
    unsigned int skyBefore; /* 0x00 */
    unsigned int skyAfter;  /* 0x04 */
    char pad_08[0x24 - 0x08];
} GCS_LevelConfig;

typedef struct GCS_Globals {
    char pad_0000[0x10];
    int progress; /* 0x10 */
    char pad_0014[0x441A8 - 0x14];
    int level;               /* 0x441A8 */
    GCS_LevelConfig *config; /* 0x441AC */
    int skyChange;           /* 0x441B0 */
} GCS_Globals;

extern GCS_Globals g_gcs;
extern void LEVEL_SetSkyVisibility__FUiUi(unsigned int visible, unsigned int mask);

void GCS_LevelUpdate__Fv(void)
{
    LEVEL_SetSkyVisibility__FUiUi(
        g_gcs.progress < g_gcs.skyChange ? g_gcs.config->skyBefore : g_gcs.config->skyAfter,
        0xFFFFFFFF);
}
