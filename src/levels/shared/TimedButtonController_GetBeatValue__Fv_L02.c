extern float D_L02_348E64;
extern float TimedButtonController_GetAbsoluteBeatValue__Fv(void);

float TimedButtonController_GetBeatValue__Fv(void)
{
    return TimedButtonController_GetAbsoluteBeatValue__Fv() - D_L02_348E64;
}
