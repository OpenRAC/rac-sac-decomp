/* NAVMESH_GetMeshIdFromSignature__FUi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the index of the loaded navigation mesh with the given signature, or
 * -1 if there is none.
 */

typedef struct NavMeshHeader {
    char pad_00[0x1C];
    unsigned int signature;                 /* 0x1C */
} NavMeshHeader;

typedef struct NavMesh {
    const NavMeshHeader *header;            /* 0x00 */
    char pad_04[0x14 - 0x04];
} NavMesh;

extern NavMesh *D_L01_0031C588;
extern unsigned int D_L01_0031C58C;

int NAVMESH_GetMeshIdFromSignature__FUi(unsigned int signature)
{
    unsigned int i;

    for (i = 0; i < D_L01_0031C58C; i++) {
        if (D_L01_0031C588[i].header->signature == signature) return i;
    }
    return -1;
}
