/* Forward the operation to the existing handler. */

extern float MOBY_GetLocalCollisionRadius__FPC8MobyForm(int);

void MOBY_GetLocalCollisionRadius__FPC4Moby(int argument1)
{
    MOBY_GetLocalCollisionRadius__FPC8MobyForm (*(int *)(*(int *)(argument1 + 0x40) + 4) + (unsigned int)*(unsigned char *)(argument1 + 0x44) * 0x34);
}
