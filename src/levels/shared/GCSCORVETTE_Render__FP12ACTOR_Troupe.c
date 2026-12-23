/* GCSCORVETTE_Render__FP12ACTOR_Troupe -- 580 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every living corvette that is on screen, tinted by the scene
 * colour scaled with its own shade.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[3];
    VEC3 pos;
} MATRIX43;

typedef struct Actor {
    struct Actor *next;                     /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008;
    unsigned char dead;                     /* 0x009 */
    unsigned char visible;                  /* 0x00A */
    char pad_00B[0xB5];
    VEC3 pos;                               /* 0x0C0 */
    char pad_0CC[0x30];
    MATRIX43 modelMatrix;                   /* 0x0FC */
    char pad_12C[0x134];
    float scale;                            /* 0x260 */
    char pad_264[0xC];
    float shade;                            /* 0x270 */
    char pad_274[0x1C4];
    struct LWANIM_Instance *anim;           /* 0x438 */
} Actor;

typedef struct ActorList {
    Actor *first;                           /* 0x00 */
} ActorList;

typedef struct ActorBlock {
    struct ActorBlock *next;                /* 0x00 */
    char pad_04[8];
    ActorList *actors;                      /* 0x0C */
} ActorBlock;

typedef struct LWMODEL_Material {
    int handle;                             /* 0x00 */
} LWMODEL_Material;

typedef struct LWMODEL_File {
    char pad_00[0x1C];
} LWMODEL_File;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ActorBlock *blocks;                     /* 0x08 */
    char pad_0C[0x10];
    LWMODEL_Material material;              /* 0x1C */
    LWMODEL_File model;                     /* 0x20 */
} ACTOR_Troupe;

extern unsigned int *G_UberBOG;

extern void LWMODEL_RenderAnimatedInstancesBegin__FP12LWMODEL_FileP16LWMODEL_Material(
    LWMODEL_File *model, LWMODEL_Material *material);
extern unsigned char DISPLAY_IsShellVisible__FPC4VEC3ff(const VEC3 *pos, float inner, float outer);
extern struct LWMODEL_PackedInstance *LWMODEL_AllocInstances__FUi(unsigned int count);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(
    struct LWMODEL_PackedInstance *instance, const LWMODEL_File *model, const MATRIX43 *matrix,
    unsigned int colour);
extern void LWMODEL_RenderAnimatedInstances__FP22LWMODEL_PackedInstanceiP12LWMODEL_FileP16LWMODEL_MaterialP15LWANIM_Instancei(
    struct LWMODEL_PackedInstance *instances, int count, LWMODEL_File *model,
    LWMODEL_Material *material, struct LWANIM_Instance *anim, int flags);
extern void LWMODEL_RenderAnimatedInstancesEnd__FP12LWMODEL_FileP16LWMODEL_Material(
    LWMODEL_File *model, LWMODEL_Material *material);

void GCSCORVETTE_Render__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    unsigned int scene = *G_UberBOG;
    float red = (int)(scene & 0xFF) - 255;
    float green = (scene >> 8) & 0xFF;
    float blue = (scene >> 16) & 0xFF;
    ActorBlock *block;
    Actor *actor;

    LWMODEL_RenderAnimatedInstancesBegin__FP12LWMODEL_FileP16LWMODEL_Material(
        &troupe->model, &troupe->material);
    for (block = troupe->blocks; block != 0; block = block->next) {
        for (actor = block->actors->first; actor != 0; actor = actor->next) {
            if (!actor->dead) {
                actor->visible = DISPLAY_IsShellVisible__FPC4VEC3ff(&actor->pos,
                    actor->scale * 3.5f, actor->scale * 7.0f);
                if (actor->visible & 1) {
                    int green8 = green * actor->shade;
                    int blue8 = blue * actor->shade;
                    int red8 = red * actor->shade + 255.0f;
                    unsigned int opaqueGreen = (green8 << 8) | 0xFF000000;
                    unsigned int colour = (blue8 << 16) | opaqueGreen | red8;
                    struct LWMODEL_PackedInstance *instance = LWMODEL_AllocInstances__FUi(1);

                    LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(
                        instance, &troupe->model, &actor->modelMatrix, colour);
                    LWMODEL_RenderAnimatedInstances__FP22LWMODEL_PackedInstanceiP12LWMODEL_FileP16LWMODEL_MaterialP15LWANIM_Instancei(
                        instance, 1, &troupe->model, &troupe->material, actor->anim, 0);
                }
            }
        }
    }
    LWMODEL_RenderAnimatedInstancesEnd__FP12LWMODEL_FileP16LWMODEL_Material(
        &troupe->model, &troupe->material);
}
