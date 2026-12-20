/* ICONMENU_BeginAddingMenuItems__FP9tICONMENUPvUi -- 164 bytes. LEVEL1.REL 0x0B1440 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x54; 7 of 41 words differ.
 * The control flow, the memset call and the register setup match. After the
 * memset, the constant field stores are scheduled in a different order:
 * retail stores two of the layout fields first and the paired fields later,
 * with the zero stores in another sequence, while the compiled code does
 * the reverse. Mismatch class is store ordering.
 *
 * Initialises an icon menu for adding items. If the owner pointer is
 * misaligned it marks the menu invalid by writing -1 to one field and
 * returns 0; otherwise it clears the structure, sets the layout fields and
 * owner, and returns 1.
 *
 * Reopen with the stores written in retail's final order, grouping each
 * constant with the field that shares its register, and trying the zero
 * stores earlier; the compiler appears to reorder stores of the same
 * constant, so another variation is to assign through a chained expression.
 */
typedef struct tICONMENU {
    void *owner_00;             /* 0x00 */
    char pad_04[4];
    int f_08;                   /* 0x08 */
    char pad_0c[0x0C];
    int f_18;                   /* 0x18 */
    char pad_1c[0x10];
    unsigned int f_2c;          /* 0x2C */
    int f_30;                   /* 0x30 */
    int f_34;                   /* 0x34 */
    int f_38;                   /* 0x38 */
    int f_3c;                   /* 0x3C */
    char pad_40[0x10];
    int f_50;                   /* 0x50 */
    int f_54;                   /* 0x54 */
    int f_58;                   /* 0x58 */
    char pad_5c[4];
    int f_60;                   /* 0x60 */
} tICONMENU;

extern void memset(void *ptr, int value, unsigned int size);

int ICONMENU_BeginAddingMenuItems__FP9tICONMENUPvUi(tICONMENU *menu, void *owner, unsigned int flags)
{
    if (((unsigned int)owner & 3) != 0) {
        menu->f_50 = -1;
        return 0;
    }
    memset(menu, 0, 0x68);
    menu->f_08 = 5;
    menu->owner_00 = owner;
    menu->f_58 = 0xE0;
    menu->f_60 = 0x100;
    menu->f_30 = 0xE0;
    menu->f_38 = 0x100;
    menu->f_3c = 0x110;
    menu->f_2c = flags;
    menu->f_18 = 8;
    menu->f_50 = 0;
    menu->f_34 = 0;
    menu->f_54 = 0;
    return 1;
}
