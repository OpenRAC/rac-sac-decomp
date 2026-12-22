/* KudzuHelp_InitType__FP8MobyType -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the moby type of the kudzu help trigger and forgets that its help
 * message was already shown.
 */

struct MobyType;
extern struct MobyType *D_L23_0020C580;
extern void HUDHELP_ForgetHelpWasShown__Fi(int help);

void KudzuHelp_InitType__FP8MobyType(struct MobyType *type)
{
    D_L23_0020C580 = type;
    HUDHELP_ForgetHelpWasShown__Fi(-0xBA);
}
