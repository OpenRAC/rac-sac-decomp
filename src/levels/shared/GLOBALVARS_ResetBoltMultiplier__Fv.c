extern void GLOBAL_SetFlag__FUiUcUc(unsigned int index, unsigned char value, unsigned char mask);

void GLOBALVARS_ResetBoltMultiplier__Fv(void)
{
    GLOBAL_SetFlag__FUiUcUc(0x4D, 1, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x4E, 0, 0xFF);
}
