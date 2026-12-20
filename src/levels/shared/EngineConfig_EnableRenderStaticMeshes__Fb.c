/* EngineConfig_EnableRenderStaticMeshes__Fb -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the static-mesh render byte of the engine configuration that the
 * global MCP data points to: 0xFF when enabled, 0 when disabled.
 */

extern char *g_pMcpGlobals;

void EngineConfig_EnableRenderStaticMeshes__Fb(int enable)
{
    unsigned char *config = **(unsigned char ***)(g_pMcpGlobals + 0x1C09C);

    if (config) {
        unsigned char value = 0xFF;

        if (!enable) {
            value = 0;
        }
        config[0x5D] = value;
    }
}
