/* Forward the operation to the existing handler. */

extern void PAR_DestroyGroup__FP9PAR_Group(void *);

void ShardGunShot_Term__FP4Moby(int argument1)
{
    PAR_DestroyGroup__FP9PAR_Group((unsigned char *)(*(int *)(argument1 + 0x58) + 0x18));
}
