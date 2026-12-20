/* GlobalWad_ResetLoadedFlags__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the loaded-asset head tables held by the global MCP state, and
 * the second table only when its flag is set.
 */

typedef struct McpGlobalsWad {
    char pad_00[0x40];
    int flag_40;                /* 0x40 */
    char pad_44[0x50 - 0x44];
    void *table_50;             /* 0x50 */
    char pad_54[0x5C - 0x54];
    void *table_5C;             /* 0x5C */
} McpGlobalsWad;

extern McpGlobalsWad *g_pMcpGlobals;

extern void func_FE_064250(void *table);

void GlobalWad_ResetLoadedFlags__Fv(void)
{
    func_FE_064250(g_pMcpGlobals->table_50);
    if (g_pMcpGlobals->flag_40 != 0) {
        func_FE_064250(g_pMcpGlobals->table_5C);
    }
}
