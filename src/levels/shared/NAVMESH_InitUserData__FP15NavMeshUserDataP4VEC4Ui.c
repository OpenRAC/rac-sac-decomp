/* NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4Ui -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches an owner to a navigation mesh and finds the face it stands on.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct NavMeshHeader {
    char pad_00[0x1C];
    unsigned int signature;                 /* 0x1C */
} NavMeshHeader;

typedef struct NavMesh {
    const NavMeshHeader *header;            /* 0x00 */
    char pad_04[0x14 - 0x04];
} NavMesh;

extern NavMesh *D_L01_0031C588;

typedef struct NavMeshUserData {
    unsigned char meshId;                   /* 0x00 */
    unsigned char face;                     /* 0x01 */
    unsigned char targetFace;               /* 0x02 */
} NavMeshUserData;

extern unsigned char func_L01_041898(NavMesh *mesh, void *point, unsigned int startFace, unsigned char *inside);

void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4Ui(NavMeshUserData *data, VEC4 *pos, unsigned int meshId)
{
    unsigned char face;

    data->targetFace = 0xFF;
    face = func_L01_041898(&D_L01_0031C588[meshId], pos, 0xFF, 0);
    data->meshId = meshId;
    data->face = face;
}
