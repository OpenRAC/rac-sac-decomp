/* Forward the operation to the existing handler. */

extern int BeeMine_IsPoisonous__FP4Moby(int);

int SwarmManager_IsPoisonous__FP4Moby(int argument1)
{
    return BeeMine_IsPoisonous__FP4Moby(*(int *)(*(int *)(argument1 + 0x58) + 0xb0));
}
