/* func_L01_023D38 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the UMD and MCP interface layers, then sets the global variables to their first
 * values.
 */

typedef struct tGLOBALVARS_ALL tGLOBALVARS_ALL;

typedef struct McpGlobals {
    char pad_000[0x3E0];
    char globalVars[1];             /* 0x3E0 */
} McpGlobals;

extern McpGlobals *g_pMcpGlobals;
extern void UMD_Init__Fv(void);
extern int MCPI_Init__Fv(void);
extern void GLOBALVARS_Init__FP15tGLOBALVARS_ALLb(tGLOBALVARS_ALL *globals, int keepOptions);

void func_L01_023D38(void)
{
    UMD_Init__Fv();
    MCPI_Init__Fv();
    GLOBALVARS_Init__FP15tGLOBALVARS_ALLb((tGLOBALVARS_ALL *)g_pMcpGlobals->globalVars, 0);
}
