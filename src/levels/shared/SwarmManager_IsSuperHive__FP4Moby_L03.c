/* Forward the operation to the existing handler. */

extern int BeeMine_IsSuperHive__FP4Moby(int);

int SwarmManager_IsSuperHive__FP4Moby(int argument1)
{
    return BeeMine_IsSuperHive__FP4Moby(*(int *)(*(int *)(argument1 + 0x58) + 0xb0));
}
