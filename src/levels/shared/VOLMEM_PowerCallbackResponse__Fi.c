/* VOLMEM_PowerCallbackResponse__Fi -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the power-callback response to the hook in the global MCP data;
 * returns 1 when a hook was called and 0 when none is installed.
 */

extern char *g_pMcpGlobals;

int VOLMEM_PowerCallbackResponse__Fi(int response)
{
    void (*hook)(int) = *(void (**)(int))(g_pMcpGlobals + 0x19C);

    if (hook) {
        hook(response);
        return 1;
    }
    return 0;
}
