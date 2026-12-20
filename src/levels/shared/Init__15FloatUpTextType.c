/* Init__15FloatUpTextType -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/sn_reg_frame.c (commit 3470a58cb).
 */

struct ACTOR_Type;
extern void *D_L01_003B2C48[];
extern struct ACTOR_Type D_L01_002AF260;
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *begin, struct ACTOR_Type *record);

void Init__15FloatUpTextType(void)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L01_003B2C48, &D_L01_002AF260);
}
