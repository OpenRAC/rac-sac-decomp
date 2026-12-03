/* Forward the operation to the existing handler. */

extern void PLAYER_Activate__FP6PLAYER(int);

void SetPlayer__FP4Moby(int argument1)
{
    PLAYER_Activate__FP6PLAYER(**(int **)(argument1 + 0x58));
}
