/* NAVMESH_UpdateOwnerPos__FP8NavigateP4VEC4 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the face of the navigation mesh the owner stands on now, starting from
 * the face it was on before.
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

typedef struct Navigate {
    char pad_00[0x2C];
    NavMeshUserData *userData;              /* 0x2C */
} Navigate;

extern unsigned char func_L01_041898(NavMesh *mesh, void *point, unsigned int startFace, unsigned char *inside);

void NAVMESH_UpdateOwnerPos__FP8NavigateP4VEC4(Navigate *self, VEC4 *pos)
{
    NavMeshUserData *data = self->userData;

    data->face = func_L01_041898(&D_L01_0031C588[data->meshId], pos, data->face, 0);
}
