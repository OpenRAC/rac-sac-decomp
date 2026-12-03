extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);

int GLOBALVARS_IsInHardcoreMode__Fv(void)
{
    return GLOBAL_GetFlag__FUiUc(0x4A, 0xFF) != 0;
}
