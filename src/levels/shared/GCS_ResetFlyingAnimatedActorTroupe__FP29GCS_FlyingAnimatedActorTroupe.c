/* GCS_ResetFlyingAnimatedActorTroupe__FP29GCS_FlyingAnimatedActorTroupe -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the common animated troupe state and its two animation blocks.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_17E5F0.c.
 */

extern void GCS_AnimatedTroupeCommonReset__FP24GCS_AnimatedTroupeCommon(void *common);
extern void LWANIM_TableReset__FP12LWANIM_Table(void *table);
extern void LWANIM_AccumulatorReset__FP18LWANIM_Accumulator(void *accumulator);

void GCS_ResetFlyingAnimatedActorTroupe__FP29GCS_FlyingAnimatedActorTroupe(char *record)
{
    GCS_AnimatedTroupeCommonReset__FP24GCS_AnimatedTroupeCommon(record + 0x1C);
    LWANIM_TableReset__FP12LWANIM_Table(record + 0x28);
    LWANIM_AccumulatorReset__FP18LWANIM_Accumulator(record + 0x30);
}
