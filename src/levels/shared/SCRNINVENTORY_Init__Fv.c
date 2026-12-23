/* SCRNINVENTORY_Init__Fv -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the state of the inventory screen: nothing selected, the two item
 * tables attached and every scale at one.
 */

typedef struct InventoryState {
    char pad_000[0x8];
    int unk_08;                             /* 0x008 */
    int unk_0C;                             /* 0x00C */
    int unk_10;                             /* 0x010 */
    int unk_14;                             /* 0x014 */
    char pad_018[0xE4];
    void *unk_FC;                           /* 0x0FC */
    void *unk_100;                          /* 0x100 */
    float unk_104;                          /* 0x104 */
    char pad_108[0x10];
    float unk_118;                          /* 0x118 */
    char pad_11C[0x10];
    float unk_12C;                          /* 0x12C */
    char pad_130[0x14];
    float unk_144;                          /* 0x144 */
    char pad_148[0x10];
    float unk_158;                          /* 0x158 */
    char pad_15C[0x10];
    float unk_16C;                          /* 0x16C */
    char pad_170[0x14];
} InventoryState;

extern void *memset(void *dst, int value, unsigned int size);
extern InventoryState D_L01_003AA0B8;
extern char D_L01_002672B8[];
extern char D_L01_002672E0[];

void SCRNINVENTORY_Init__Fv(void)
{
    memset(&D_L01_003AA0B8, 0, sizeof(D_L01_003AA0B8));
    D_L01_003AA0B8.unk_08 = 0;
    D_L01_003AA0B8.unk_0C = 0;
    D_L01_003AA0B8.unk_10 = -1;
    D_L01_003AA0B8.unk_14 = -1;
    D_L01_003AA0B8.unk_104 = 1.0f;
    D_L01_003AA0B8.unk_118 = 1.0f;
    D_L01_003AA0B8.unk_12C = 1.0f;
    D_L01_003AA0B8.unk_144 = 1.0f;
    D_L01_003AA0B8.unk_158 = 1.0f;
    D_L01_003AA0B8.unk_16C = 1.0f;
    D_L01_003AA0B8.unk_FC = D_L01_002672B8;
    D_L01_003AA0B8.unk_100 = D_L01_002672E0;
}
