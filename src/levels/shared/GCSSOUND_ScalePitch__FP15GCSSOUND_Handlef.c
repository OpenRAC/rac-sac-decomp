/* Forward the operation to the existing handler. */

extern void SOUND_SetPitchScale__FUif(float, int);

void GCSSOUND_ScalePitch__FP15GCSSOUND_Handlef(float argument1, int argument2)
{
    SOUND_SetPitchScale__FUif(argument1, (long)*(int *)(argument2 + 8));
}
