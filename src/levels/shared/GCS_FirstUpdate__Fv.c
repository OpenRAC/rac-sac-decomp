/* GCS_FirstUpdate__Fv -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the first update of the entities and of the ship, and clears the
 * looping flag.
 */

extern void GCS_EntityFirstUpdate__Fv(void);
extern void GCSHIP_FirstUpdate__Fv(void);

extern unsigned char g_looping;

void GCS_FirstUpdate__Fv(void)
{
    GCS_EntityFirstUpdate__Fv();
    GCSHIP_FirstUpdate__Fv();
    g_looping = 0;
}
