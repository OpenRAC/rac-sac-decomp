/* Forward the operation to the existing handler. */

extern void MOBY_StopSound__FUi(int);

void GCP_Deactivate__FP6PLAYER(int argument1)
{
    MOBY_StopSound__FUi((long)*(int *)(argument1 + 0xc2c));
}
