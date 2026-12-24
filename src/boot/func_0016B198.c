/* func_0016B198 -- 280 bytes.
 *
 * A function of the boot executable at 0x0016B198; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills the static description of an output type: name, version, the functions
 * that serve it and the size 3276 of its object. Returns the description.
 */

typedef struct Description {
    const char *name;       /* 0x00 */
    unsigned int version;   /* 0x04 */
    int unk_08;             /* 0x08 */
    int (*call_0C)();       /* 0x0C */
    int (*call_10)();       /* 0x10 */
    char pad_14[0x4];
    int unk_18;             /* 0x18 */
    int (*call_1C)();       /* 0x1C */
    int (*call_20)();       /* 0x20 */
    int (*call_24)();       /* 0x24 */
    char pad_28[0x18];
    int unk_40;             /* 0x40 */
    int size;               /* 0x44 */
    char pad_48[0x18];
    int (*call_60)();       /* 0x60 */
    int (*call_64)();       /* 0x64 */
    int (*call_68)();       /* 0x68 */
    int (*call_6C)();       /* 0x6C */
    int (*call_70)();       /* 0x70 */
    int (*call_74)();       /* 0x74 */
    char pad_78[0x24];
    int (*call_9C)();       /* 0x9C */
    char pad_A0[0x4];
} Description;

extern const char D_00202240[];
extern Description D_001B8060;
extern int func_0016C230();
extern int func_0016C240();
extern int func_0016C270();
extern int func_0016C2B8();
extern int func_0016C2E0();
extern int func_0016C2E8();
extern int func_0016C2F0();
extern int func_0016C318();
extern int func_0016C320();
extern int func_0016C330();
extern int func_0016C358();
extern int func_0016C398();
extern void *func_001848AC(void *dest, int value, unsigned int size);

Description *func_0016B198(void)
{
    func_001848AC(&D_001B8060, 0, sizeof(Description));
    D_001B8060.name = D_00202240;
    D_001B8060.version = 0x10100;
    D_001B8060.unk_08 = 0;
    D_001B8060.call_0C = func_0016C230;
    D_001B8060.call_10 = func_0016C240;
    D_001B8060.unk_18 = 0;
    D_001B8060.call_1C = func_0016C2B8;
    D_001B8060.call_20 = func_0016C2F0;
    D_001B8060.call_24 = func_0016C320;
    D_001B8060.call_60 = func_0016C270;
    D_001B8060.call_64 = func_0016C2E0;
    D_001B8060.call_68 = func_0016C2E8;
    D_001B8060.call_6C = func_0016C318;
    D_001B8060.call_70 = func_0016C330;
    D_001B8060.call_9C = func_0016C358;
    D_001B8060.call_74 = func_0016C398;
    D_001B8060.unk_40 = 17;
    D_001B8060.size = 3276;
    return &D_001B8060;
}
