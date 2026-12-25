/* GadgetBotController_ActivateChallenge__FUi -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts one of the controller's challenges: shows the revisit text when it was
 * played before, drops the level's backup and requests the segment of the
 * challenge.
 */

typedef struct ControllerParams {
    char pad_00[8];
    signed char segments[4];        /* 0x08 */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    ControllerParams *params;       /* 0x54 */
} Moby;

extern Moby *D_L04_00289C94;
extern int D_L04_00289C9C;
extern int G_levelId;

extern unsigned int GadgetBotGlobal_GetSectionPlayedCount__FUiUi(unsigned int section, unsigned int level);
extern void RENDEREFFECT_ActivateRevisitText__Fv(void);
extern void LEVEL_ResetBogBackup__Fv(void);
extern void GadgetBotController_Reset__FbT0(int a, int b);

void GadgetBotController_ActivateChallenge__FUi(unsigned int challenge)
{
    ControllerParams *params = D_L04_00289C94->params;

    if (GadgetBotGlobal_GetSectionPlayedCount__FUiUi(challenge, G_levelId))
        RENDEREFFECT_ActivateRevisitText__Fv();
    LEVEL_ResetBogBackup__Fv();
    D_L04_00289C9C = params->segments[challenge];
    GadgetBotController_Reset__FbT0(1, 0);
}
