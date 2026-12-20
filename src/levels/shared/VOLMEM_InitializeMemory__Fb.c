/* VOLMEM_InitializeMemory__Fb -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the volatile-memory initialize callback stored in the MCP globals;
 * returns 0 when no callback is registered and 1 otherwise.
 */

extern char *g_pMcpGlobals;

int VOLMEM_InitializeMemory__Fb(int clear)
{
    void (*initialize)(int) = *(void (**)(int))(g_pMcpGlobals + 0x188);

    if (initialize != 0) {
        initialize(clear);
        return 1;
    }
    return 0;
}
