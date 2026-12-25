/* VehicleSectionEnder_AnyForwardEnemyActive__Fv -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an enemy that attacks from the front is still active in this level.
 */

extern unsigned int G_levelId;
extern int Snowmobile_AnyActive__Fv(void);
extern int EnemyDropship_AnyActive__Fv(void);
extern int EnemyVan_AnyActive__Fv(void);

int VehicleSectionEnder_AnyForwardEnemyActive__Fv(void)
{
    switch (G_levelId) {
    case 8: {
        int active = 0;

        if (Snowmobile_AnyActive__Fv() || EnemyDropship_AnyActive__Fv()) {
            active = 1;
        }
        return active;
    }
    case 17:
        return EnemyDropship_AnyActive__Fv();
    case 26:
        return EnemyVan_AnyActive__Fv();
    }
    return 0;
}
