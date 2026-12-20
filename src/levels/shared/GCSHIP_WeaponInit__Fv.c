/* GCSHIP_WeaponInit__Fv -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the player bullet-trail config and a local material, makes
 * one pass that creates a missile troupe per table record, then refreshes
 * the weapon config.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_134E20.c.
 */

extern char D_L24_00227540[];
extern char D_L24_0025C960[];
extern char D_L24_003A5D98[];

void GCSPAR_RefreshPlayerBulletTrailConfig__FP30GCSPAR_PlayerBulletTrailConfig(void *cfg);
void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(void *mat, unsigned int a1, unsigned int a2, int a3);
void LWMODEL_MaterialReset__FP16LWMODEL_Material(void *mat);
void GCS_CreatePlayerMissileActorTroupe__FP28GCS_PlayerMissileActorTroupe18GCS_MissileModelIDPC16LWMODEL_MaterialPC23GCS_PlayerMissileConfig(void *troupe, int model, void *mat, void *cfg);
void GCSHIP_WeaponRefreshConfig__Fv(void);

void GCSHIP_WeaponInit__Fv(void)
{
    char buf[0x10];
    unsigned int i;

    GCSPAR_RefreshPlayerBulletTrailConfig__FP30GCSPAR_PlayerBulletTrailConfig(D_L24_00227540);
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(buf, 0xFFFFFFFFu, 0xFFFFFFFFu, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(buf);
    for (i = 0; i < 1; i++) {
        GCS_CreatePlayerMissileActorTroupe__FP28GCS_PlayerMissileActorTroupe18GCS_MissileModelIDPC16LWMODEL_MaterialPC23GCS_PlayerMissileConfig(
            D_L24_003A5D98 + i * 0x3C,
            *(int *)(D_L24_0025C960 + i * 0x64),
            buf,
            D_L24_0025C960 + i * 0x64 + 8);
    }
    GCSHIP_WeaponRefreshConfig__Fv();
}
