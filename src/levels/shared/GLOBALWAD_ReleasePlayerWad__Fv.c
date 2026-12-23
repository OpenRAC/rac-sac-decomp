/* GLOBALWAD_ReleasePlayerWad__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the memory of the player wad, if there is one, and forgets the wad.
 */

typedef struct McpGlobals {
    char pad_00[0x40];
    int player_wad_ready;           /* 0x40 */
    char pad_44[0x18];
    void *player_wad;               /* 0x5C */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *ptr;
} McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void GLOBALWAD_ReleasePlayerWad__Fv(void)
{
    if (g_pMcpGlobals.ptr->player_wad != 0) {
        _Free__6ApeMemPv10ApeMemPool(g_pMcpGlobals.ptr->player_wad, 0);
    }
    g_pMcpGlobals.ptr->player_wad_ready = 0;
    g_pMcpGlobals.ptr->player_wad = 0;
}
