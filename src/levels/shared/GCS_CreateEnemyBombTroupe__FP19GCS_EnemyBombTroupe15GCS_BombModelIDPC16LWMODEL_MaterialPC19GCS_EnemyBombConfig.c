/* GCS_CreateEnemyBombTroupe__FP19GCS_EnemyBombTroupe15GCS_BombModelIDPC16LWMODEL_MaterialPC19GCS_EnemyBombConfig -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of the enemy bombs, picks its model, applies its configuration and
 * registers the particle systems of its two jets and of its blast ring.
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

typedef struct GCS_BombJet {
    int texture;                            /* 0x00 */
    unsigned int material;                  /* 0x04 */
    char pad_08[0x40];
} GCS_BombJet;

typedef struct GCS_EnemyBombConfig {
    char pad_00[0x60];
    GCS_BombJet jets[2];                    /* 0x60 */
    int ringTexture;                        /* 0xF0 */
    unsigned int ringMaterial;              /* 0xF4 */
} GCS_EnemyBombConfig;

typedef struct GCS_EnemyBombTroupe {
    char pad_00[0x1C];
    const LWMODEL_File *model;              /* 0x1C */
    TroupeTag tag;                          /* 0x20 */
    char pad_21[0x1F];
    int jetSystems[2];                      /* 0x40 */
    int ringSystem;                         /* 0x48 */
} GCS_EnemyBombTroupe;

extern char D_L24_0025ACA8[];
extern LWMODEL_File D_L24_003A4270[];

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern void GCS_RefreshEnemyBombTroupe__FP19GCS_EnemyBombTroupePC19GCS_EnemyBombConfig(GCS_EnemyBombTroupe *troupe, const GCS_EnemyBombConfig *config);
extern int JET_FlameRegisterSystem__FUi(unsigned int material);
extern int GCSPAR_RingRegisterParticleSystem__FUi(unsigned int material);

/* Presumably an empty hook: the original copies the byte and never uses it. */
static __inline__ void NotifyCreated(TroupeTag tag)
{
}

void GCS_CreateEnemyBombTroupe__FP19GCS_EnemyBombTroupe15GCS_BombModelIDPC16LWMODEL_MaterialPC19GCS_EnemyBombConfig(
    GCS_EnemyBombTroupe *troupe, int id, const struct LWMODEL_Material *material, const GCS_EnemyBombConfig *config)
{
    unsigned int i;

    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, D_L24_0025ACA8);
    troupe->model = &D_L24_003A4270[id];
    NotifyCreated(troupe->tag);
    GCS_RefreshEnemyBombTroupe__FP19GCS_EnemyBombTroupePC19GCS_EnemyBombConfig(troupe, config);
    for (i = 0; i < 2; i++) {
        troupe->jetSystems[i] = JET_FlameRegisterSystem__FUi(config->jets[i].material);
    }
    troupe->ringSystem = GCSPAR_RingRegisterParticleSystem__FUi(config->ringMaterial);
}
