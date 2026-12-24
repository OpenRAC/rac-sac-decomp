/* GCS_InitModels__Fv -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the moby type that holds the shared models, registers their collision
 * meshes and sizes the animation system for the model with the most bones.
 * Returns false when the type or one of its models is not as expected.
 */

#define MODEL_COUNT 27

typedef struct ApeGeomDef ApeGeomDef;
typedef struct CollisionMesh CollisionMesh;

typedef struct GCS_Model {
    int unk_00;                     /* 0x00 */
    ApeGeomDef *geom;               /* 0x04 */
    char pad_08[0x0C];
    const CollisionMesh *collision; /* 0x14 */
    char pad_18[0x1C];
} GCS_Model;

typedef struct MobyType {
    int unk_00;                     /* 0x00 */
    GCS_Model *models;              /* 0x04 */
    char pad_08[0x40];
    unsigned char modelCount;       /* 0x48 */
} MobyType;

typedef struct GCS_State {
    GCS_Model *models;              /* 0x00 */
    char pad_04[0x441A0];
} GCS_State;

extern GCS_State g_gcs;

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void GCSWORLD_RegisterCollisionMesh__FPC13CollisionMesh(const CollisionMesh *mesh);
extern int LWMODEL_GetBoneCount__FP10ApeGeomDef(ApeGeomDef *geom);
extern void LWANIM_Init__Fii(int first_count, int second_count);

int GCS_InitModels__Fv(void)
{
    MobyType *type = MOBY_GetType__FUi(0xD32B703A);
    GCS_Model *models = type->models;
    GCS_Model *model;
    int most;
    int i;

    if (type->modelCount != MODEL_COUNT)
        return 0;
    for (model = models; model != models + MODEL_COUNT; model++) {
        if (model->geom == 0)
            return 0;
        if (model->collision != 0)
            GCSWORLD_RegisterCollisionMesh__FPC13CollisionMesh(model->collision);
    }
    g_gcs.models = type->models;
    most = 0;
    for (i = 0; i < MODEL_COUNT; i++) {
        int count = LWMODEL_GetBoneCount__FP10ApeGeomDef(models[i].geom);
        most = count < most ? most : count;
    }
    LWANIM_Init__Fii(64, most);
    return 1;
}
