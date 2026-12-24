/* GCS_CreateEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupe18GCS_MissileModelIDPC16LWMODEL_MaterialPC22GCS_EnemyMissileConfig -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of the enemy missiles, picks its model and applies its configuration.
 *
 * The original copies the byte at 0x20 to a local and never reads it; the copy is kept
 * as the retail code performs it.
 */

typedef struct LWMODEL_File {
    char pad_00[0x14];
} LWMODEL_File;

/* A member without a size. */
typedef struct Empty {
} Empty;

/* One byte of a troupe, handed over by value; its meaning is unknown. */
typedef struct TroupeTag {
    Empty base;
    unsigned char unk_00;                   /* 0x00 */
} TroupeTag;

typedef struct GCS_EnemyMissileConfig GCS_EnemyMissileConfig;

typedef struct GCS_EnemyMissileActorTroupe {
    char pad_00[0x1C];
    const LWMODEL_File *model;              /* 0x1C */
    TroupeTag tag;                          /* 0x20 */
} GCS_EnemyMissileActorTroupe;

extern char D_L24_0025C728[];
extern LWMODEL_File D_L24_003A5A68[];

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern void GCS_RefreshEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupePC22GCS_EnemyMissileConfig(GCS_EnemyMissileActorTroupe *troupe, const GCS_EnemyMissileConfig *config);

/* Presumably an empty hook: the original copies the byte and never uses it. */
static __inline__ void NotifyCreated(TroupeTag tag)
{
}

void GCS_CreateEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupe18GCS_MissileModelIDPC16LWMODEL_MaterialPC22GCS_EnemyMissileConfig(
    GCS_EnemyMissileActorTroupe *troupe, int id, const struct LWMODEL_Material *material, const GCS_EnemyMissileConfig *config)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, D_L24_0025C728);
    troupe->model = &D_L24_003A5A68[id];
    NotifyCreated(troupe->tag);
    GCS_RefreshEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupePC22GCS_EnemyMissileConfig(troupe, config);
}
