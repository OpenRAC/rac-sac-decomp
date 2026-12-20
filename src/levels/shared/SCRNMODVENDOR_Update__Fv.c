/* SCRNMODVENDOR_Update__Fv -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the mode-selected step, then looks up the current item and requests
 * a background load for its entry when it is not scrolling, then updates
 * the vendor's moby.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D1C60.c.
 */

struct Block_003A9A48 { char pad0[0x14]; int f14; };
struct Tbl_Data { char pad0[0x30]; int *tbl[1]; };
struct Entry_Item { char pad0[0x24]; int f24; };
struct Entry_Rec { char pad_00[8]; int f08; int f0C; };

extern int D_L01_00266F84;
extern struct Block_003A9A48 D_L01_003A9A48;
extern void func_L01_0AA3F8(void);
extern void func_L01_0AA418(void);
extern void func_L01_0AA7E8(void);
extern void *ICONHORMENU_GetCurrentItemNode__FP12tICONHORMENU(void *set);
extern int ICONHORMENU_IsScrolling__FP12tICONHORMENU(void *set);
extern int GADGET_IsTransformed__FUi(unsigned int id);
extern struct Tbl_Data *GADGET_GetData__FUi(unsigned int id);
extern void BACKG_TEXTSTREAMER_RequestLoad__FUiUi(unsigned int a, unsigned int b);
extern void SCRNMODVENDOR_UpdateMoby__Fv(void);

void SCRNMODVENDOR_Update__Fv(void)
{
    struct Entry_Item *item;
    struct Tbl_Data *data;
    struct Entry_Rec *v;
    int transformed;
    int t;
    int w;

    switch (D_L01_00266F84) {
    case 0:
        break;
    case 1:
        func_L01_0AA3F8();
        break;
    case 2:
        func_L01_0AA7E8();
        break;
    case 3:
        func_L01_0AA418();
        break;
    }
    item = ICONHORMENU_GetCurrentItemNode__FP12tICONHORMENU((void *)&D_L01_003A9A48);
    if (item != 0) {
        t = D_L01_003A9A48.f14;
        transformed = GADGET_IsTransformed__FUi(item->f24);
        data = GADGET_GetData__FUi(item->f24);
        v = data != 0 ? (struct Entry_Rec *)data->tbl[t] : 0;
        if (v != 0) {
            w = transformed != 0 ? v->f0C : v->f08;
            if (w != 0) {
                if (ICONHORMENU_IsScrolling__FP12tICONHORMENU((void *)&D_L01_003A9A48) == 0)
                    BACKG_TEXTSTREAMER_RequestLoad__FUiUi(0, w);
            }
        }
    }
    SCRNMODVENDOR_UpdateMoby__Fv();
}
