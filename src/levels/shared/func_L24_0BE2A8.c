/* func_L24_0BE2A8 -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Packs every actor of the troupe into the instance batches of its model and
 * renders them.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX43 {
    VEC3 axis[3];                   /* 0x00 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;

typedef struct LWANIM_Context {
    char pad_00[0x54];
} LWANIM_Context;

typedef struct LWANIM_Accumulator {
    int state;
} LWANIM_Accumulator;

typedef struct Actor {
    MATRIX43 matrix;                /* 0x00 */
    VEC3 velocity;                  /* 0x30 */
    float time;                     /* 0x3C */
    float rate;                     /* 0x40 */
    LWANIM_Context context;         /* 0x44 */
} Actor;

typedef struct Group {
    struct Group *next;             /* 0x00 */
    char pad_04[8];
    Actor *actors;                  /* 0x0C */
    int count;                      /* 0x10 */
} Group;

typedef struct LWMODEL_File LWMODEL_File;
typedef struct LWANIM_Batch LWANIM_Batch;
typedef struct LWMODEL_PackedInstance LWMODEL_PackedInstance;

typedef struct LWMODEL_Material {
    char pad_00[0xC];
} LWMODEL_Material;

typedef struct UberBOG {
    unsigned int field_00;          /* 0x00 */
} UberBOG;

typedef struct Troupe {
    char pad_00[8];
    Group *groups;                  /* 0x08 */
    char pad_0C[0x10];
    LWMODEL_File *model;            /* 0x1C */
    char pad_20[4];
    LWMODEL_Material material;      /* 0x24 */
    LWANIM_Accumulator accumulator; /* 0x30 */
} Troupe;

extern UberBOG *G_UberBOG;

extern LWANIM_Batch *LWANIM_BatchBegin__FPiP18LWANIM_Accumulator(int *count, LWANIM_Accumulator *accumulator);
extern LWMODEL_PackedInstance *LWANIM_BatchNext__FP14LWANIM_Context(LWANIM_Context *context);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(
    LWMODEL_PackedInstance *out, const LWMODEL_File *model, const MATRIX43 *matrix, unsigned int light);
extern void LWANIM_RenderBatches__FPC12LWMODEL_FilePC16LWMODEL_MaterialiP12LWANIM_Batchi(
    const LWMODEL_File *model, const LWMODEL_Material *materials, int materialCount, LWANIM_Batch *batches, int batchCount);

void func_L24_0BE2A8(Troupe *self)
{
    LWMODEL_File *model = self->model;
    LWMODEL_Material *material = &self->material;
    unsigned int light = G_UberBOG->field_00;
    int batchCount;
    LWANIM_Batch *batches = LWANIM_BatchBegin__FPiP18LWANIM_Accumulator(&batchCount, &self->accumulator);
    Group *group;

    for (group = self->groups; group != 0; group = group->next) {
        Actor *actor = group->actors;
        Actor *end = actor + group->count;

        for (; actor != end; actor++) {
            LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(
                LWANIM_BatchNext__FP14LWANIM_Context(&actor->context), model, &actor->matrix, light);
        }
    }
    LWANIM_RenderBatches__FPC12LWMODEL_FilePC16LWMODEL_MaterialiP12LWANIM_Batchi(model, material, 1, batches, batchCount);
}
