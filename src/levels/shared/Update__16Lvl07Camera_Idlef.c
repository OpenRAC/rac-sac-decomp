/* Forward the operation to the existing handler. */

extern void Lvl07Camera_UpdateHover__FP4Moby(int);

void Update__16Lvl07Camera_Idlef(int argument1)
{
    Lvl07Camera_UpdateHover__FP4Moby(*(int *)(*(int *)(argument1 + 4) + 0x10));
}
