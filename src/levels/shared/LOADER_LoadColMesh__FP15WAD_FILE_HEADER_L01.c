/* LOADER_LoadColMesh__FP15WAD_FILE_HEADER -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the collision mesh cached in the WAD file header, loading it from
 * the embedded data block on first use.
 */

struct WAD_FILE_HEADER {
    char pad00[0x78];             /* 0x00 */
    int mesh_loaded;              /* 0x78 */
    void *mesh;                   /* 0x7C */
    char pad80[0xC0 - 0x80];      /* 0x80 */
    unsigned char mesh_data[1];   /* 0xC0 */
};

extern void *COL_LoadMesh__FPUc(unsigned char *data);

void *LOADER_LoadColMesh__FP15WAD_FILE_HEADER(struct WAD_FILE_HEADER *header)
{
    void *mesh;

    if (header == 0)
        return 0;
    if (header->mesh_loaded != 0)
        return header->mesh;
    mesh = COL_LoadMesh__FPUc(header->mesh_data);
    header->mesh = mesh;
    header->mesh_loaded = 1;
    return mesh;
}
