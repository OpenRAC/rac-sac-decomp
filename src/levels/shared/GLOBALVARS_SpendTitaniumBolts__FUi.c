/* GLOBALVARS_SpendTitaniumBolts__FUi -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Deducts titanium bolts from the stored count if enough are held; returns whether it did.
 */
/* Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_028510.c. */
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int index, unsigned char value, unsigned char mask);

int GLOBALVARS_SpendTitaniumBolts__FUi(unsigned int value)
{
    unsigned int previous = GLOBAL_GetFlag__FUiUc(0x37, 0xff);
    if (value > previous)
        return 0;
    GLOBAL_SetFlag__FUiUcUc(0x37, (previous - value) & 0xff, 0xff);
    return 1;
}
