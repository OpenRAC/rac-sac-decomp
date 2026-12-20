/* TimedButtonController_InitType__FP8MobyType -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the difficulty-selected timed button value into the controller's
 * shared float. The type argument is not used.
 */

struct MobyType;

extern int LEVEL_GetDifficulty__Fv(void);
extern float D_L02_0024A768[];
extern float D_L02_00212380;

void TimedButtonController_InitType__FP8MobyType(struct MobyType *type)
{
    D_L02_00212380 = D_L02_0024A768[LEVEL_GetDifficulty__Fv()];
}
