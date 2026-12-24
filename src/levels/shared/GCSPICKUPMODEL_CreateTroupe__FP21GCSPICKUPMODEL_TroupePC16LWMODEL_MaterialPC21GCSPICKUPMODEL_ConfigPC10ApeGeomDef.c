/* GCSPICKUPMODEL_CreateTroupe__FP21GCSPICKUPMODEL_TroupePC16LWMODEL_MaterialPC21GCSPICKUPMODEL_ConfigPC10ApeGeomDef -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of one kind of pickup model, applies its configuration and
 * builds the light-weight model from the given geometry.
 *
 * The original copies the byte at 0x30 to a local and never reads it; the copy is
 * kept as the retail code performs it.
 */

typedef struct LWFileSlot {
    char pad_00[0x14];
} LWFileSlot;

typedef struct Empty {
} Empty;

/* One byte of the troupe, handed over by value; its meaning is unknown. */
typedef struct TroupeTag {
    Empty base;
    unsigned char unk_00;                   /* 0x00 */
} TroupeTag;

typedef struct PickupTroupe {
    char pad_00[0x1C];
    LWFileSlot file;                        /* 0x1C */
    TroupeTag tag;                          /* 0x30 */
    char pad_31[3];
    const void *config;                     /* 0x34 */
    float invScale;                         /* 0x38 */
} PickupTroupe;

extern char D_L24_0025C7C8[];
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern void GCSPICKUPMODEL_RefreshTroupe__FP21GCSPICKUPMODEL_TroupePC21GCSPICKUPMODEL_Config(PickupTroupe *troupe, const void *config);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWFileSlot *file, const void *geom);

/* Presumably an empty hook: the original copies the byte and never uses it. */
static __inline__ void NotifyCreated(TroupeTag tag)
{
}

void GCSPICKUPMODEL_CreateTroupe__FP21GCSPICKUPMODEL_TroupePC16LWMODEL_MaterialPC21GCSPICKUPMODEL_ConfigPC10ApeGeomDef(PickupTroupe *troupe, const void *material, const void *config, const void *geom)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, D_L24_0025C7C8);
    NotifyCreated(troupe->tag);
    GCSPICKUPMODEL_RefreshTroupe__FP21GCSPICKUPMODEL_TroupePC21GCSPICKUPMODEL_Config(troupe, config);
    LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&troupe->file, geom);
}
