/* LOADER_LoadCollisionMesh__FP15WAD_FILE_HEADER -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the collision mesh of a file, falling back to a default mesh, and
 * makes it the active one. Returns 0 only when no mesh could be made.
 */

typedef struct CollisionMesh {
    char pad_00[0x18];
    int field_18;               /* 0x18 */
} CollisionMesh;

typedef struct WAD_FILE_HEADER {
    char pad_00[0x78];
    int mesh_loaded;            /* 0x78 */
} WAD_FILE_HEADER;

extern CollisionMesh *G_pPrimaryCollisionMesh;

extern CollisionMesh *LOADER_LoadColMesh__FP15WAD_FILE_HEADER(WAD_FILE_HEADER *file);
extern void LOADER_ReleaseCollisionMesh__Fv(void);
extern CollisionMesh *COL_CreateDefaultMesh__Fv(void);
extern void COLDRAW_Init__FP13CollisionMesh(CollisionMesh *mesh);
extern void COL_SetActiveMesh__FP13CollisionMesh(CollisionMesh *mesh);

int LOADER_LoadCollisionMesh__FP15WAD_FILE_HEADER(WAD_FILE_HEADER *file)
{
    if (file != 0) {
        if (file->mesh_loaded != 0)
            return file->mesh_loaded == 1;
        G_pPrimaryCollisionMesh = LOADER_LoadColMesh__FP15WAD_FILE_HEADER(file);
        if (G_pPrimaryCollisionMesh != 0 && G_pPrimaryCollisionMesh->field_18 == 0)
            LOADER_ReleaseCollisionMesh__Fv();
    }
    if (G_pPrimaryCollisionMesh == 0) {
        G_pPrimaryCollisionMesh = COL_CreateDefaultMesh__Fv();
        if (G_pPrimaryCollisionMesh == 0) {
            file->mesh_loaded = 2;
            return 0;
        }
    }
    COLDRAW_Init__FP13CollisionMesh(G_pPrimaryCollisionMesh);
    COL_SetActiveMesh__FP13CollisionMesh(G_pPrimaryCollisionMesh);
    if (file != 0)
        file->mesh_loaded = 1;
    return 1;
}
