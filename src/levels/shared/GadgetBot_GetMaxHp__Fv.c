/* GadgetBot_GetMaxHp__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the full health of a gadget bot on the current level.
 */

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern unsigned int G_levelId;

float GadgetBot_GetMaxHp__Fv(void)
{
    return ENEMYSTATS_GetHealth__FUiUib(0xA75103E8, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}
