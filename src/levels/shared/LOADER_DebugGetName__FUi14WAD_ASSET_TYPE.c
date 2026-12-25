/* LOADER_DebugGetName__FUi14WAD_ASSET_TYPE -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a printable name for an asset, in one of three buffers used in turn: its
 * file name without path and extension, or its signature in hexadecimal when it is
 * not loaded. The text put in the buffer first is overwritten at once.
 */

typedef struct WAD_ASSET {
    int unk_00;                     /* 0x00 */
    char name[1];                   /* 0x04 */
} WAD_ASSET;

extern int D_FE_0010880C;
extern char D_FE_001BF248[3][128];

extern WAD_ASSET *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);
extern char *strcpy(char *dst, const char *src);
extern int sprintf(char *out, const char *format, ...);

char *LOADER_DebugGetName__FUi14WAD_ASSET_TYPE(unsigned int signature, int type)
{
    char *name = D_FE_001BF248[D_FE_0010880C];
    WAD_ASSET *asset;
    char *slash;
    char *p;

    D_FE_0010880C = (D_FE_0010880C + 1) % 3;
    asset = LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(signature, type);
    if (asset != 0) {
        strcpy(name, "(null)");
        strcpy(name, asset->name);
        slash = name;
        for (p = name; *p != 0; p++) {
            if (*p == '/' || *p == '\\') {
                slash = p;
            }
            if (*p == '.') {
                *p = 0;
                break;
            }
        }
        return slash + 1;
    }
    sprintf(name, "0x%x", signature);
    return name;
}
