/* Forward the operation to the existing handler. */

extern int GU_ClampToFloor__FP4VEC3fPfb(void *, void *, void *, float);

int Klunk_SetToGround__FP4Moby(int argument1)
{
    return GU_ClampToFloor__FP4VEC3fPfb ((unsigned char *)(argument1 + 0x30), (unsigned char *)0x0, (unsigned char *)0x1, 2.0);
}
