/* SCRNSKINSCREEN_UnlockSizeMattersSkins__Fv -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlocks the four skins given for a Size Matters save and records it.
 */

typedef struct {
    char pad_00000[0x199D4];
    unsigned int unlockedSkins;  /* 0x199D4 */
} GlobalVars;

typedef struct { GlobalVars *vars; } GlobalVarsRef;

extern GlobalVarsRef pGV;
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);

void SCRNSKINSCREEN_UnlockSizeMattersSkins__Fv(void)
{
    pGV.vars->unlockedSkins |= 0x10;
    pGV.vars->unlockedSkins |= 0x40;
    pGV.vars->unlockedSkins |= 0x20;
    pGV.vars->unlockedSkins |= 0x08;
    GLOBAL_SetFlag__FUiUcUc(0xCF, 1, 0xFF);
}
