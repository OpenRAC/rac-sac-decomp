/* Forward the operation to the existing handler. */

extern int STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(int, void *);

int GetDesiredState__15AlertSuspicious(int argument1)
{
    return STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData (argument1, *(int **)(argument1 + 0x10));
}
