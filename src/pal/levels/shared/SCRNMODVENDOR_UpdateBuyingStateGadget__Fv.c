/* SCRNMODVENDOR_UpdateBuyingStateGadget__Fv -- 356 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the purchase question of the mod vendor: asks whether to buy the selected mod,
 * then buys it or goes back to browsing according to the answer.
 */

struct tICONHORMENU;
struct GADGET_Data;

typedef struct VendorItem {
    char pad_00[0x24];
    unsigned int gadget;            /* 0x24 */
} VendorItem;

typedef struct GADGET_ModDef {
    char pad_00[0x10];
    int name;                       /* 0x10 */
} GADGET_ModDef;

extern struct tICONHORMENU D_L01_003A9A48;
extern int D_L01_002670A4;
extern char D_L01_00266FA0[];

extern VendorItem *ICONHORMENU_GetCurrentItemNode__FP12tICONHORMENU(struct tICONHORMENU *menu);
extern struct GADGET_Data *GADGET_GetDataDef__FUi(unsigned int gadget);
extern struct GADGET_Data *GADGET_GetData__FUi(unsigned int gadget);
extern GADGET_ModDef *GADGET_GetModDef__FUi(unsigned int mod);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);
extern void HUDDIAG_Show__FUiPcN21(unsigned int type, char *text, char *accept, char *cancel);
extern int HUDDIAG_GetLastInput__Fv(void);
extern void HUDDIAG_Terminate__Fb(int flag);
extern unsigned int func_L01_0AA390(void);
extern void SCRNMODVENDOR_ProcessPurchase__Fv(void);

void SCRNMODVENDOR_UpdateBuyingStateGadget__Fv(void)
{
    VendorItem *item = ICONHORMENU_GetCurrentItemNode__FP12tICONHORMENU(&D_L01_003A9A48);
    unsigned int input;

    if (item != 0) {
        unsigned int mod;
        GADGET_ModDef *def;

        GADGET_GetDataDef__FUi(item->gadget);
        mod = func_L01_0AA390();
        def = GADGET_GetModDef__FUi(mod);
        if (def != 0) {
            int name = def->name;

            sprintf(D_L01_00266FA0, GetStr__Fi(0x704), GetStr__Fi(name));
        }
        if (mod != 0 && !GADGET_IsModInstalled__FUiUi(item->gadget, mod)) {
            HUDDIAG_Show__FUiPcN21(3, D_L01_00266FA0, GetStr__Fi(0xA7A), GetStr__Fi(0x71D));
        } else {
            D_L01_002670A4 = 0;
        }
    }
    input = HUDDIAG_GetLastInput__Fv();
    GADGET_GetData__FUi(item->gadget);
    GADGET_GetDataDef__FUi(item->gadget);
    switch (input) {
    case 0:
        break;
    case 1:
        HUDDIAG_Terminate__Fb(0);
        SCRNMODVENDOR_ProcessPurchase__Fv();
        break;
    case 2:
        HUDDIAG_Terminate__Fb(0);
        D_L01_002670A4 = 0;
        break;
    }
}
