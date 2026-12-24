/* TimedButtonController_TypeReset__FP8MobyType -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reloads the value chosen by the difficulty and clears the score. The type
 * argument is not used.
 */

struct MobyType;

extern int LEVEL_GetDifficulty__Fv(void);
extern float D_L02_0024A768[];
extern float D_L02_00212380;
extern int D_L02_00349410;
extern int D_L02_00349414;
extern int D_L02_00349418;
extern int D_L02_0034942C;
extern float D_L02_00348E64;

void TimedButtonController_TypeReset__FP8MobyType(struct MobyType *type)
{
    D_L02_00212380 = D_L02_0024A768[LEVEL_GetDifficulty__Fv()];
    D_L02_00349410 = 0;
    D_L02_00349414 = 0;
    D_L02_00349418 = 1;
    D_L02_0034942C = 0;
    D_L02_00348E64 = 0.0f;
}
