/* Forward the operation to the existing handler. */

extern void SOUND_SetPosition__FUiPC4VEC3(int, unsigned long long);

void GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(int argument1, unsigned long long argument2)
{
    SOUND_SetPosition__FUiPC4VEC3((long)*(int *)(argument1 + 8), argument2);
}
