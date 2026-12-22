/* func_L01_01E770 -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Offers the gadgets and modifications in the shops that the reached level allows: those of
 * a level and of all the levels before it.
 */

typedef struct GlobalVars {
    char pad0[0xECC];
    int furthestLevel;
} GlobalVars;

extern GlobalVars *pGV;
extern void GADGET_SetSellableStatus__FUib(unsigned int gadget, int sellable);
extern void GADGET_SetModSellableStatus__FUiUib(unsigned int gadget, unsigned int mod, int sellable);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void LEVEL_SetSpecialMoveSellability__Fv(void);

void func_L01_01E770(void)
{
    switch (pGV->furthestLevel) {
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        GADGET_SetModSellableStatus__FUiUib(7, 16, 1);
        GADGET_SetModSellableStatus__FUiUib(5, 11, 1);
    case 22:
    case 23:
    case 24:
        GADGET_SetModSellableStatus__FUiUib(8, 20, 1);
        GADGET_SetModSellableStatus__FUiUib(7, 17, 1);
        GADGET_SetModSellableStatus__FUiUib(5, 10, 1);
    case 21:
        GADGET_SetModSellableStatus__FUiUib(8, 19, 1);
    case 19:
    case 20:
        GADGET_SetSellableStatus__FUib(35, 1);
        GADGET_SetSellableStatus__FUib(5, 1);
    case 16:
    case 17:
    case 18:
        GADGET_SetSellableStatus__FUib(16, 1);
        GADGET_SetSellableStatus__FUib(7, 1);
    case 14:
    case 15:
        GADGET_SetModSellableStatus__FUiUib(4, 7, 1);
    case 13:
        GADGET_SetModSellableStatus__FUiUib(4, 8, 1);
        GADGET_SetSellableStatus__FUib(8, 1);
    case 11:
    case 12:
        GADGET_SetSellableStatus__FUib(18, 1);
    case 10:
        GADGET_SetSellableStatus__FUib(26, 1);
        GADGET_SetModSellableStatus__FUiUib(9, 23, 1);
    case 9:
        GADGET_SetModSellableStatus__FUiUib(9, 22, 1);
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        GADGET_SetModSellableStatus__FUiUib(2, 2, 1);
        GADGET_SetModSellableStatus__FUiUib(2, 1, 1);
    case 3:
        GADGET_SetModSellableStatus__FUiUib(6, 13, 1);
        GADGET_SetModSellableStatus__FUiUib(3, 4, 1);
    case 1:
    case 2:
        if (GLOBALVARS_IsInReplayMode__Fv())
            GADGET_SetSellableStatus__FUib(10, 1);
        GADGET_SetSellableStatus__FUib(14, 1);
    }
    LEVEL_SetSpecialMoveSellability__Fv();
}
