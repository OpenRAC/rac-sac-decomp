/* GCS_EntityReset__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the nine reset hooks of the GCS entity table in order.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F8670.c.
 */

typedef struct {
    void (*init)(void);     /* 0x00 */
    void (*reset)(void);    /* 0x04 */
    char pad_08[0xC];
} Entry;

extern Entry D_L24_0025AB38[9];

void GCS_EntityReset__Fv(void)
{
    int i;

    for (i = 0; i < 9; i++)
        D_L24_0025AB38[i].reset();
}
