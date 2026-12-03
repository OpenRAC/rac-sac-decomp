extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

void GLOBALVARS_SetAlienCodeAsFound__FUiUi(unsigned int level, unsigned int position)
{
    unsigned int level_index = level - 1;
    unsigned int bit = position + 4 * (level_index & 1) - 1;
    GLOBAL_SetFlagBit__FUiUcUc((level_index >> 1) + 0x38, 1, bit);
}
