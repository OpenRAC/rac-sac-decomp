/* GCS_AnimatedTroupeCommonCreate__FP24GCS_AnimatedTroupeCommonPC12LWMODEL_FilePC11LWANIM_FilePC16LWMODEL_Material -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the model and the animations of an animated troupe and resets it.
 *
 * The original copies the byte at 0x08 to a local and never reads it; the copy is kept
 * as the retail code performs it.
 */

/* A member without a size. */
typedef struct Empty {
} Empty;

/* One byte of a troupe, handed over by value; its meaning is unknown. */
typedef struct TroupeTag {
    Empty base;
    unsigned char unk_00;                   /* 0x00 */
} TroupeTag;

typedef struct GCS_AnimatedTroupeCommon {
    const struct LWMODEL_File *model;       /* 0x00 */
    const struct LWANIM_File *anim;         /* 0x04 */
    TroupeTag tag;                          /* 0x08 */
} GCS_AnimatedTroupeCommon;

extern void GCS_AnimatedTroupeCommonReset__FP24GCS_AnimatedTroupeCommon(GCS_AnimatedTroupeCommon *common);

/* Presumably an empty hook: the original copies the byte and never uses it. */
static __inline__ void NotifyCreated(TroupeTag tag)
{
}

void GCS_AnimatedTroupeCommonCreate__FP24GCS_AnimatedTroupeCommonPC12LWMODEL_FilePC11LWANIM_FilePC16LWMODEL_Material(
    GCS_AnimatedTroupeCommon *common, const struct LWMODEL_File *model, const struct LWANIM_File *anim,
    const struct LWMODEL_Material *material)
{
    common->model = model;
    common->anim = anim;
    NotifyCreated(common->tag);
    GCS_AnimatedTroupeCommonReset__FP24GCS_AnimatedTroupeCommon(common);
}
