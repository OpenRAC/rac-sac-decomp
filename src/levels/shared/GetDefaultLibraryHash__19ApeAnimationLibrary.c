/* GetDefaultLibraryHash__19ApeAnimationLibrary -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/frontend/FRONTEND_003E40.c.
 */

extern char D_FE_0012E288[];

unsigned int GenerateHash32__7ApeHashPCc(void *);

unsigned int GetDefaultLibraryHash__19ApeAnimationLibrary(void)
{
    return GenerateHash32__7ApeHashPCc(D_FE_0012E288);
}
