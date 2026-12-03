/* Forward the operation to the existing handler. */

extern void StartFall__24BoltThief_FallIntoCombat(int);

void BoltThief_StartFall__FP4Moby(int argument1)
{
    StartFall__24BoltThief_FallIntoCombat(*(int *)(argument1 + 0x58) + 0x20c);
}
