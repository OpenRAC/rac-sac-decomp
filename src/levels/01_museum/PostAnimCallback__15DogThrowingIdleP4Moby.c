/* Forward the operation to the existing handler. */

extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(void *, void *, int, int, int);

void PostAnimCallback__15DogThrowingIdleP4Moby(int argument1, float *argument2)
{
    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3 (argument2, (unsigned int *)(*(int *)(*(int *)(argument1 + 4) + 0xc) + 0x68), 0x12, 1, 0);
}
