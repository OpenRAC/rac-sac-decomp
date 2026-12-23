/* GCS_LevelInit__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the configuration of the space combat level.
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
extern int G_levelId;
extern GCS_LevelConfig D_L24_0025A910[];

void GCS_LevelInit__Fv(void)
{
    g_gcs.skyChange = 1000000;
    if (G_levelId == 24) {
        g_gcs.level = 0;
    }
    g_gcs.config = &D_L24_0025A910[g_gcs.level];
}
