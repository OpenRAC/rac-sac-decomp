/* Forward the operation to the existing handler. */

extern int STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(int, void *);

int GetDesiredState__11AlertPatrol(int argument1)
{
    return STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData (argument1, *(int **)(argument1 + 0x24));
}
