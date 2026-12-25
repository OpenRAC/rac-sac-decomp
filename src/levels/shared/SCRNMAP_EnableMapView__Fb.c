/* SCRNMAP_EnableMapView__Fb -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows or forbids the map view and marks the current level's map to match.
 */

extern int G_levelId;
extern unsigned char D_L01_0026307C;

extern void GAMEMAP_EnableLevelMap__FUib(unsigned int level, int enable);

void SCRNMAP_EnableMapView__Fb(int enable)
{
    D_L01_0026307C = enable;
    GAMEMAP_EnableLevelMap__FUib(G_levelId, enable);
}
