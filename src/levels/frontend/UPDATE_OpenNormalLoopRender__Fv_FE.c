/* UPDATE_OpenNormalLoopRender__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Wraps the HUD render in two profiler blocks.
 */

extern char D_FE_00114B98[];
extern char D_FE_00114BE8[];

extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern void HUD_Render__Fv(void);

void UPDATE_OpenNormalLoopRender__Fv(void)
{
    PROFILER_BeginBlock__FPCcUi(D_FE_00114B98, 0);
    PROFILER_BeginBlock__FPCcUi(D_FE_00114BE8, 0);
    HUD_Render__Fv();
    PROFILER_EndBlock__FPCc(D_FE_00114BE8);
}
