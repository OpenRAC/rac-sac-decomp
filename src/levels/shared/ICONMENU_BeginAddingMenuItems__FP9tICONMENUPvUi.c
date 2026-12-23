/* ICONMENU_BeginAddingMenuItems__FP9tICONMENUPvUi -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the icon menu and sets up its default layout; an unaligned item
 * buffer marks the menu invalid instead.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ICONHORMENU_BeginAddingMenuItems__FP12tICONHORMENUPv.c.
 */
typedef struct tICONMENU {
    void *items;                /* 0x00 */
    unsigned char pad_04[4];
    int visibleSlots;           /* 0x08 */
    unsigned char pad_0C[0xC];
    int unk_18;                 /* 0x18 */
    unsigned char pad_1C[0x10];
    unsigned int unk_2C;        /* 0x2C */
    int unk_30;                 /* 0x30 */
    int unk_34;                 /* 0x34 */
    int unk_38;                 /* 0x38 */
    int unk_3C;                 /* 0x3C */
    unsigned char pad_40[0x10];
    int adding;                 /* 0x50 */
    int count;                  /* 0x54 */
    int scissorLeft;            /* 0x58 */
    unsigned char pad_5C[4];
    int scissorRight;           /* 0x60 */
    unsigned char pad_64[4];
} tICONMENU;

extern void *memset(void *dst, int value, unsigned int size);

int ICONMENU_BeginAddingMenuItems__FP9tICONMENUPvUi(tICONMENU *self, void *items, unsigned int param)
{
    if ((unsigned int)items & 3) {
        self->adding = -1;
        return 0;
    }
    memset(self, 0, sizeof(tICONMENU));
    self->items = items;
    self->adding = 0;
    self->unk_30 = 0xE0;
    self->unk_38 = 0x100;
    self->scissorLeft = 0xE0;
    self->scissorRight = 0x100;
    self->unk_3C = 0x110;
    self->unk_2C = param;
    self->unk_18 = 8;
    self->unk_34 = 0;
    self->count = 0;
    self->visibleSlots = 5;
    return 1;
}
