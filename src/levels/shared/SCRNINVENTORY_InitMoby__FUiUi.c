/* SCRNINVENTORY_InitMoby__FUiUi -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the inventory object by group and item id, keeps it as the shown
 * one and reports whether it was found.
 */

typedef struct BogItem {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} BogItem;                          /* 0x34 */

typedef struct BogGroup {
    char pad_00[0x4];
    BogItem *items;                 /* 0x04 */
    char pad_08[0x28];
    unsigned int id;                /* 0x30 */
    char pad_34[0x14];
    unsigned char itemCount;        /* 0x48 */
    char pad_49[0x7];
} BogGroup;                         /* 0x50 */

typedef struct UberBOG {
    char pad_00[0x34];
    BogGroup *groups;               /* 0x34 */
    unsigned int groupCount;        /* 0x38 */
} UberBOG;

struct InventoryState {
    char pad_00[0x88];
    BogItem *active;                /* 0x88 */
};

extern struct InventoryState D_L01_003AA0B8;
extern UberBOG *G_UberBOG;
extern unsigned char D_L01_00267320;
extern unsigned char D_L01_00267321;

int SCRNINVENTORY_InitMoby__FUiUi(unsigned int groupId, unsigned int itemId)
{
    BogGroup *groups;
    unsigned int i;

    if (groupId == 0) {
        return 0;
    }

    D_L01_003AA0B8.active = 0;
    groups = G_UberBOG->groups;
    D_L01_00267320 = D_L01_00267321 = 0;
    for (i = 0; i < G_UberBOG->groupCount; i++) {
        if (groups[i].id == groupId) {
            BogItem *items;
            unsigned int j;

            D_L01_00267320 = 1;
            items = groups[i].items;
            for (j = 0; j < groups[i].itemCount; j++) {
                if (items[j].id == itemId) {
                    D_L01_00267321 = 1;
                    D_L01_003AA0B8.active = &items[j];
                    break;
                }
            }
            break;
        }
    }
    return D_L01_003AA0B8.active != 0;
}
