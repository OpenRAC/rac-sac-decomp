extern void LEVEL_OnSuccessfulCompletion__Fv(void);
extern void UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(int level);

void DamController_MovieFinishedCB__FPv(void *context)
{
    LEVEL_OnSuccessfulCompletion__Fv();
    UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(28);
}
