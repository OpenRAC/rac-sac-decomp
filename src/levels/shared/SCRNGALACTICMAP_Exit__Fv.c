/* SCRNGALACTICMAP_Exit__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the galactic map screen: drops the streamed text targets, gives the
 * map buffers back and clears the two buffer pointers.
 * The result of BACKG_TEXTSTREAMER_UnRegisterAllTargets is not used.
 */

extern int BACKG_TEXTSTREAMER_UnRegisterAllTargets__Fv(void);
extern void GAMEMAP_ReleaseMapBuffers__Fv(void);
extern void *D_L01_0026238C;
extern void *D_L01_00262390;

void SCRNGALACTICMAP_Exit__Fv(void)
{
    BACKG_TEXTSTREAMER_UnRegisterAllTargets__Fv();
    GAMEMAP_ReleaseMapBuffers__Fv();
    D_L01_0026238C = 0;
    D_L01_00262390 = 0;
}
