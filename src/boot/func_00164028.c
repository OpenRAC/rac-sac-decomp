/* func_00164028 -- 240 bytes.
 *
 * A function of the boot executable at 0x00164028; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Clears a static description of 0x70 bytes, fills in a text address, a
 * version number, ten callbacks and three numbers, and returns its address.
 */

typedef struct Description {
    const char *name;                        /* 0x00 */
    unsigned int version;                    /* 0x04 */
    char pad_08[0x4];
    int field_0C;                            /* 0x0C */
    void *callback_10;                       /* 0x10 */
    void *callback_14;                       /* 0x14 */
    void *callback_18;                       /* 0x18 */
    char pad_1C[0x4];
    void *callback_20;                       /* 0x20 */
    void *callback_24;                       /* 0x24 */
    void *callback_28;                       /* 0x28 */
    void *callback_2C;                       /* 0x2C */
    char pad_30[0x10];
    int field_40;                            /* 0x40 */
    int field_44;                            /* 0x44 */
    char pad_48[0x8];
    void *callback_50;                       /* 0x50 */
    void *callback_54;                       /* 0x54 */
    char pad_58[0x14];
    void *callback_6C;                       /* 0x6C */
} Description;

extern Description D_001B7EA8;
extern const char D_00201C30[];

extern void *func_001848AC(void *dst, int value, unsigned int size);
extern int func_00166B40();
extern int func_00166B68();
extern int func_00166B90();
extern int func_00166BB8();
extern int func_00166BE0();
extern int func_00166C08();
extern int func_00166C30();
extern int func_00166C58();
extern int func_00166C60();
extern int func_00166C68();

Description *func_00164028(void)
{
    func_001848AC(&D_001B7EA8, 0, sizeof(Description));
    D_001B7EA8.name = D_00201C30;
    D_001B7EA8.version = 0x10100;
    D_001B7EA8.field_0C = 10;
    D_001B7EA8.callback_10 = func_00166B40;
    D_001B7EA8.callback_14 = func_00166B68;
    D_001B7EA8.callback_18 = func_00166B90;
    D_001B7EA8.callback_20 = func_00166BB8;
    D_001B7EA8.callback_24 = func_00166BE0;
    D_001B7EA8.callback_28 = func_00166C08;
    D_001B7EA8.callback_2C = func_00166C30;
    D_001B7EA8.callback_50 = func_00166C58;
    D_001B7EA8.callback_54 = func_00166C60;
    D_001B7EA8.callback_6C = func_00166C68;
    D_001B7EA8.field_40 = 8;
    D_001B7EA8.field_44 = 0x160;
    return &D_001B7EA8;
}
