/* Map the two explicit font page codes to their page indices. */

int MCP_GetFontPage__FUc(unsigned char code)
{
    if ((unsigned char)(code - 0x92) < 2)
        return code - 0x92;
    return 0;
}
