/* LEVEL_ResetGlobalVars__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the global variables back to their initial values, keeping the options, and
 * resets what depends on them.
 */

typedef struct tGLOBALVARS_ALL tGLOBALVARS_ALL;

typedef struct McpGlobals {
    char pad_00[0x3E0];
    char vars[1];                   /* 0x3E0 */
} McpGlobals;

extern McpGlobals *g_pMcpGlobals;
extern void GLOBALVARS_Init__FP15tGLOBALVARS_ALLb(tGLOBALVARS_ALL *globals, int keepOptions);
extern void func_L01_01E618(void);
extern void func_L01_01E658(void);

void LEVEL_ResetGlobalVars__Fv(void)
{
    GLOBALVARS_Init__FP15tGLOBALVARS_ALLb((tGLOBALVARS_ALL *)g_pMcpGlobals->vars, 1);
    func_L01_01E618();
    func_L01_01E658();
}
