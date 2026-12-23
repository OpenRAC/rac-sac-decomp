/* NAVMESH_ClampPointInsideMesh__FUiP4VEC3 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a point onto the given navigation mesh and tells whether the search
 * set its flag.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct NavMeshHeader {
    char pad_00[0x1C];
    unsigned int signature;                 /* 0x1C */
} NavMeshHeader;

typedef struct NavMesh {
    const NavMeshHeader *header;            /* 0x00 */
    char pad_04[0x14 - 0x04];
} NavMesh;

extern NavMesh *D_L01_0031C588;

extern unsigned char func_L01_041898(NavMesh *mesh, void *point, unsigned int startFace, unsigned char *inside);

unsigned char NAVMESH_ClampPointInsideMesh__FUiP4VEC3(unsigned int meshId, VEC3 *point)
{
    unsigned char clamped = 0;

    func_L01_041898(&D_L01_0031C588[meshId], point, 0xFF, &clamped);
    return clamped;
}
