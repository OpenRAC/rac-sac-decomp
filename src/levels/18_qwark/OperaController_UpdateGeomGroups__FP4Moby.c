/* OperaController_UpdateGeomGroups__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls LEVEL_OverrideGroup for each of the first five table entries, passing
 * a flag that is set when the entry index matches a stored selector word.
 */
extern void LEVEL_OverrideGroup__FUcb(unsigned char group, int flag);
extern unsigned char D_L18_0024CBE8[];
extern int D_L18_00214204;

void OperaController_UpdateGeomGroups__FP4Moby(void *self)
{
    unsigned int i;
    unsigned char *p;

    p = D_L18_0024CBE8;
    for (i = 0; i < 5; i++) {
        LEVEL_OverrideGroup__FUcb(*p, (i ^ D_L18_00214204) == 0);
        p += 0x20;
    }
}
