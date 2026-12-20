/* GCSHIP_WeaponRefreshConfig__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the ship's player missile troupe from its missile config.
 */
typedef struct GCS_PlayerMissileActorTroupe {
    char pad_00[0x3C];
} GCS_PlayerMissileActorTroupe;

typedef struct GCS_PlayerMissileConfig {
    char pad_00[0x64];
} GCS_PlayerMissileConfig;

extern GCS_PlayerMissileActorTroupe D_L24_003A5D98[];
extern GCS_PlayerMissileConfig D_L24_0025C968[];

extern void GCS_RefreshPlayerMissileActorTroupe__FP28GCS_PlayerMissileActorTroupePC23GCS_PlayerMissileConfig(GCS_PlayerMissileActorTroupe *troupe, const GCS_PlayerMissileConfig *config);

void GCSHIP_WeaponRefreshConfig__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        GCS_RefreshPlayerMissileActorTroupe__FP28GCS_PlayerMissileActorTroupePC23GCS_PlayerMissileConfig(&D_L24_003A5D98[i], &D_L24_0025C968[i]);
    }
}
