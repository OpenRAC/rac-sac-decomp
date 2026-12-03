/* Forward the operation to the existing handler. */

extern void SetHasAnimScale__6ApeObjb(int, unsigned int);

void ChangeAnimScale__17ApeAnimCompositorb(int argument1, unsigned int argument2)
{
    SetHasAnimScale__6ApeObjb(*(int *)(argument1 + 0x70), argument2);
}
