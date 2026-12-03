extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int index, unsigned char value, unsigned char mask);

void GLOBALVARS_SetTitaniumBoltAsFound__FUiUi(unsigned int level, unsigned int position)
{
    unsigned int level_index = level - 1;
    unsigned int bit = position + 4 * (level_index & 1) - 1;
    GLOBAL_SetFlagBit__FUiUcUc((level_index >> 1) + 0x28, 1, bit);
    GLOBAL_SetFlag__FUiUcUc(0x37, GLOBAL_GetFlag__FUiUc(0x37, 0xFF) + 1, 0xFF);
}
