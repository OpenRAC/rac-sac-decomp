/* func_L01_0AAF88 -- 1000 bytes. LEVEL1.REL 0x0AAF88 (30 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x50; 35 of 250 words differ.
 * The code is close but the stack spill slots for the nine hoisted
 * bounding-box addresses are assigned in a different order than retail, so
 * many stack loads and stores differ. There is also one block where scratch
 * registers are numbered differently and a pointer load is scheduled in a
 * different order near the money comparison. Mismatch class: register
 * allocation and stack frame layout.
 *
 * Builds the horizontal gadget menu: for each owned gadget it collects the
 * sellable, not-yet-installed modifications for each slot, adds an item,
 * then lays the menu out from HUD bounding boxes and sets icon spacing and
 * scroll speed.
 *
 * Reopen with the nine bounding boxes declared in a different order or in
 * an array, or with the global variables pointer read once into a local
 * before the gadget loop, since the spill order follows declaration and use
 * order.
 */
typedef struct {
    short pad_00[8];
} HUD_BoundingBox16;

typedef struct {
    char pad_00[0x20];
    unsigned int field_20;      /* 0x20 */
    unsigned int field_24;      /* 0x24 */
} ModDef;

typedef struct {
    char pad_00[0x2C];
    unsigned int field_2C;      /* 0x2C */
} DataDef;

typedef struct {
    char pad_00[0x48];
    unsigned int gadgets[40];   /* 0x48 */
    unsigned int gadgetCount;   /* 0xE8 */
    char pad_EC[0xEC8 - 0xEC];
    unsigned int money;         /* 0xEC8 */
} GLOBALVARS;

typedef struct {
    unsigned int v[3];
} Triple;

extern GLOBALVARS *pGV;
extern char D_L01_003A9A48[];
extern unsigned int D_L01_002670A0;
extern unsigned char D_L01_00266F90;
extern unsigned char D_L01_00266F92;
extern const Triple D_L01_002A0D58;

extern void *memset(void *, int, unsigned int);
extern void ICONHORMENU_BeginAddingMenuItems__FP12tICONHORMENUPv(char *menu, unsigned int arg);
extern void ICONHORMENU_AddItem__FP12tICONHORMENUUiUiUiUiUiUiUiUiUiUiUiUiUiUiUi(
    char *menu, unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4,
    unsigned int a5, unsigned int a6, unsigned int a7, unsigned int a8, unsigned int a9,
    unsigned int a10, unsigned int a11, unsigned int a12, unsigned int a13,
    unsigned int a14, unsigned int a15);
extern void ICONHORMENU_EndAddingMenuItems__FP12tICONHORMENU(char *menu);
extern void ICONHORMENU_SetIconPositionAndSizeBoxes__FP12tICONHORMENUP17HUD_BoundingBox16N81(
    char *menu, HUD_BoundingBox16 *b0, HUD_BoundingBox16 *b1, HUD_BoundingBox16 *b2,
    HUD_BoundingBox16 *b3, HUD_BoundingBox16 *b4, HUD_BoundingBox16 *b5,
    HUD_BoundingBox16 *b6, HUD_BoundingBox16 *b7, HUD_BoundingBox16 *b8);
extern void ICONHORMENU_SetIconScissorArea__FP12tICONHORMENUP17HUD_BoundingBox16(char *menu, HUD_BoundingBox16 *box);
extern void ICONHORMENU_SetIconSpacing__FP12tICONHORMENUUiUi(char *menu, unsigned int a, unsigned int b);
extern void ICONHORMENU_SetIconScrollSpeed__FP12tICONHORMENUf(char *menu, float speed);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int GADGET_IsModToBeInstalledAtSlot__FUiUiUi(unsigned int gadget, unsigned int mod, unsigned int slot);
extern int GADGET_IsModSellable__FUi(unsigned int mod);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern ModDef *GADGET_GetModDef__FUi(unsigned int mod);
extern DataDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, HUD_BoundingBox16 *box, float scale);
extern unsigned int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *self);

void func_L01_0AAF88(void)
{
    unsigned int i;

    ICONHORMENU_BeginAddingMenuItems__FP12tICONHORMENUPv(D_L01_003A9A48, D_L01_002670A0);
    D_L01_00266F90 = 0;
    D_L01_00266F92 = 0;
    for (i = 0; i < pGV->gadgetCount; i++) {
        unsigned int gadget = pGV->gadgets[i];

        if (GADGET_PlayerHasGadget__FUi(gadget)) {
            char mods[3];
            unsigned int costs[3];
            Triple ids;
            int found;
            unsigned int mod;
            unsigned int slot;

            memset(mods, 0, 3);
            found = 0;
            memset(costs, 0, 12);
            ids = D_L01_002A0D58;
            for (mod = 0; mod < 31; mod++) {
                for (slot = 0; slot < 3; slot++) {
                    if (GADGET_IsModToBeInstalledAtSlot__FUiUiUi(gadget, mod, slot)
                        && GADGET_IsModSellable__FUi(mod)
                        && !GADGET_IsModInstalled__FUiUi(gadget, mod)) {
                        mods[slot] = mod;
                        costs[slot] = GADGET_GetModDef__FUi(mods[slot])->field_24;
                        ids.v[slot] = GADGET_GetModDef__FUi(mods[slot])->field_20;
                        if (costs[slot] <= pGV->money)
                            D_L01_00266F92 = 1;
                        D_L01_00266F90 = 1;
                        found = 1;
                    }
                }
            }
            if (found) {
                ICONHORMENU_AddItem__FP12tICONHORMENUUiUiUiUiUiUiUiUiUiUiUiUiUiUiUi(
                    D_L01_003A9A48, GADGET_GetDataDef__FUi(gadget)->field_2C,
                    mods[0] ? 0x32 : 0, mods[1] ? 0x33 : 0, mods[2] ? 0x56 : 0, -1,
                    ids.v[0], ids.v[1], ids.v[2], gadget, mods[0], mods[1], mods[2],
                    costs[0], costs[1], costs[2]);
            }
        }
    }
    ICONHORMENU_EndAddingMenuItems__FP12tICONHORMENU(D_L01_003A9A48);
    {
        HUD_BoundingBox16 box;
        HUD_BoundingBox16 boxA;
        HUD_BoundingBox16 boxB;
        HUD_BoundingBox16 boxC;
        HUD_BoundingBox16 boxD;
        HUD_BoundingBox16 boxE;
        HUD_BoundingBox16 boxF;
        HUD_BoundingBox16 boxG;
        HUD_BoundingBox16 boxH;

        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1BE, &box, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1BF, &boxA, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C4, &boxB, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C5, &boxC, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C6, &boxD, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1BB, &boxE, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C4, &boxF, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C5, &boxG, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C6, &boxH, 0.0f);
        ICONHORMENU_SetIconPositionAndSizeBoxes__FP12tICONHORMENUP17HUD_BoundingBox16N81(
            D_L01_003A9A48, &box, &boxA, &boxB, &boxC, &boxD, &boxE, &boxF, &boxG, &boxH);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C2, &box, 0.0f);
        ICONHORMENU_SetIconScissorArea__FP12tICONHORMENUP17HUD_BoundingBox16(D_L01_003A9A48, &box);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1BB, &box, 0.0f);
        ICONHORMENU_SetIconSpacing__FP12tICONHORMENUUiUi(D_L01_003A9A48, GetWidth__17HUD_BoundingBox16(&box), 16);
        ICONHORMENU_SetIconScrollSpeed__FP12tICONHORMENUf(D_L01_003A9A48, 8.0f);
    }
}
