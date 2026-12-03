/* Forward the operation to the existing handler. */

extern void SOUND_SetVolume__FUif(float, int);

void GCSSOUND_ScaleVolume__FP15GCSSOUND_Handlef(float argument1, int argument2)
{
    SOUND_SetVolume__FUif(argument1, (long)*(int *)(argument2 + 8));
}
