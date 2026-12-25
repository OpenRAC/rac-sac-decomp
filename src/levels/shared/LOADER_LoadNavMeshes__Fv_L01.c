/* LOADER_LoadNavMeshes__Fv -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands every navigation mesh file of the loaded archives to the mesh system, once
 * each.
 */

typedef struct WAD_FILE_HEADER {
    char pad_00[0x70];
    struct WAD_FILE_HEADER *next;   /* 0x70 */
    char pad_74[4];
    int loaded;                     /* 0x78 */
    const unsigned char *mesh;      /* 0x7C */
    char pad_80[0x40];
    unsigned char data[1];          /* 0xC0 */
} WAD_FILE_HEADER;

extern WAD_FILE_HEADER *LOADER_FindAssetsByType__F14WAD_ASSET_TYPE(int type);
extern void NAVMESH_LoadAllMeshes__FPCUc(const unsigned char *data);

void LOADER_LoadNavMeshes__Fv(void)
{
    WAD_FILE_HEADER *file;

    for (file = LOADER_FindAssetsByType__F14WAD_ASSET_TYPE(12); file != 0; file = file->next) {
        if (file->loaded == 0) {
            const unsigned char *mesh = file->data;

            NAVMESH_LoadAllMeshes__FPCUc(mesh);
            file->mesh = mesh;
            file->loaded = 1;
        }
    }
}
