/* WAD_Load__FPCcPP10WAD_HEADERPPUc -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads a WAD file by name, trying again until it succeeds or the global
 * abort flag is raised. Returns whether the file was loaded.
 */

typedef struct WAD_HEADER WAD_HEADER;

typedef struct McpGlobals {
    char pad_00[0x2C];
    unsigned char field_2C;         /* 0x2C */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *p;
} McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;
extern int func_FE_062908(const char *name, WAD_HEADER **header, unsigned char **data, int flag);

int WAD_Load__FPCcPP10WAD_HEADERPPUc(const char *name, WAD_HEADER **header, unsigned char **data)
{
    while (!func_FE_062908(name, header, data, 0)) {
        if (g_pMcpGlobals.p->field_2C) {
            return 0;
        }
    }
    return 1;
}
