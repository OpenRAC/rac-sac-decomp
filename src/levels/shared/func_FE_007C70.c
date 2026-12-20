/* func_FE_007C70 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Begins a frame, wraps the debug-draw render in a profiler block, then ends the frame.
 *
 * Adapted from rac-sac-decomp src/levels/frontend/UPDATE_OpenNormalLoopRender__Fv_FE.c.
 */

extern char D_FE_00114B98[];

extern void UPDATE_BeginFrame__Fb(int flag);
extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern void DEBUGDRAW_Render__Fv(void);
extern void SYSTEM_EndFrame__Fv(void);

void func_FE_007C70(void)
{
    UPDATE_BeginFrame__Fb(1);
    PROFILER_BeginBlock__FPCcUi(D_FE_00114B98, 0);
    DEBUGDRAW_Render__Fv();
    PROFILER_EndBlock__FPCc(D_FE_00114B98);
    SYSTEM_EndFrame__Fv();
}
