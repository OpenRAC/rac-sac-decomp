/* func_001004C0 -- 428 bytes.
 *
 * A function of the boot executable at 0x001004C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the program state to its start values: state 5, the caller's word, the
 * current thread, three flags on, five flags off, two fields to -1, the
 * address of D_00296D48 at 0x1D0 and the other fields to 0. The executable
 * passes the address of the member at 0x1D8 to func_00113A00, whose body is
 * empty.
 */

typedef struct {
    int state;                  /* 0x00 */
    int argument;               /* 0x04 */
    char pad_08[0x4];
    int unk_0C;                 /* 0x0C */
    int thread;                 /* 0x10 */
    char pad_14[0x4];
    int unk_18;                 /* 0x18 */
    char pad_1C[0x4];
    int unk_20;                 /* 0x20 */
    int unk_24;                 /* 0x24 */
    int unk_28;                 /* 0x28 */
    int unk_2C;                 /* 0x2C */
    int unk_30;                 /* 0x30 */
    char pad_34[0x4];
    unsigned long long flags;   /* 0x38 */
    int unk_40;                 /* 0x40 */
    int unk_44;                 /* 0x44 */
    int unk_48;                 /* 0x48 */
    int unk_4C;                 /* 0x4C */
    int unk_50;                 /* 0x50 */
    int unk_54;                 /* 0x54 */
    int unk_58;                 /* 0x58 */
    int unk_5C;                 /* 0x5C */
    int unk_60;                 /* 0x60 */
    int unk_64;                 /* 0x64 */
    int unk_68;                 /* 0x68 */
    int unk_6C;                 /* 0x6C */
    char unk_70;                /* 0x70 */
    char pad_71[0xFF];
    int unk_170;                /* 0x170 */
    int unk_174;                /* 0x174 */
    char pad_178[0x10];
    int unk_188;                /* 0x188 */
    int unk_18C;                /* 0x18C */
    int unk_190;                /* 0x190 */
    int unk_194;                /* 0x194 */
    int unk_198;                /* 0x198 */
    char pad_19C[0x4];
    int unk_1A0;                /* 0x1A0 */
    int unk_1A4;                /* 0x1A4 */
    int unk_1A8;                /* 0x1A8 */
    int unk_1AC;                /* 0x1AC */
    int unk_1B0;                /* 0x1B0 */
    int unk_1B4;                /* 0x1B4 */
    int unk_1B8;                /* 0x1B8 */
    int unk_1BC;                /* 0x1BC */
    int unk_1C0;                /* 0x1C0 */
    int unk_1C4;                /* 0x1C4 */
    int unk_1C8;                /* 0x1C8 */
    int unk_1CC;                /* 0x1CC */
    void *unk_1D0;              /* 0x1D0 */
    char pad_1D4[0x4];
    char unk_1D8[0x208];        /* 0x1D8 */
    int unk_3E0;                /* 0x3E0 */
    char pad_3E4[0x1BCAC];
    int unk_1C090;              /* 0x1C090 */
    int unk_1C094;              /* 0x1C094 */
    int unk_1C098;              /* 0x1C098 */
    int unk_1C09C;              /* 0x1C09C */
    int unk_1C0A0;              /* 0x1C0A0 */
    int unk_1C0A4;              /* 0x1C0A4 */
    int unk_1C0A8;              /* 0x1C0A8 */
} State;

extern State D_00206320;
extern char D_00296D48[];
extern int func_00190C50(void);
extern void func_00113A00(void *object);

void func_001004C0(int argument)
{
    D_00206320.state = 5;
    D_00206320.argument = argument;
    D_00206320.unk_0C = 2;
    D_00206320.thread = func_00190C50();
    D_00206320.flags |= 1LL << 32;
    D_00206320.flags |= 1LL << 33;
    D_00206320.flags &= ~(1LL << 34);
    D_00206320.flags &= ~(1LL << 35);
    D_00206320.flags |= 1LL << 37;
    D_00206320.flags &= ~(1LL << 36);
    D_00206320.flags &= ~(1LL << 38);
    D_00206320.flags &= ~(1LL << 39);
    D_00206320.unk_18 = 0;
    D_00206320.unk_68 = 0;
    D_00206320.unk_170 = -1;
    D_00206320.unk_174 = 0;
    D_00206320.unk_6C = 0;
    D_00206320.unk_70 = 0;
    D_00206320.unk_28 = 0;
    D_00206320.unk_2C = 0;
    D_00206320.unk_30 = 0;
    D_00206320.unk_20 = 0;
    D_00206320.unk_24 = 0;
    D_00206320.unk_40 = 0;
    D_00206320.unk_44 = -1;
    D_00206320.unk_48 = 0;
    D_00206320.unk_4C = 0;
    D_00206320.unk_64 = 0;
    D_00206320.unk_60 = 0;
    D_00206320.unk_5C = 0;
    D_00206320.unk_58 = 0;
    D_00206320.unk_54 = 0;
    D_00206320.unk_50 = 0;
    func_00113A00(D_00206320.unk_1D8);
    D_00206320.unk_1D0 = D_00296D48;
    D_00206320.unk_3E0 = 0;
    D_00206320.unk_188 = 0;
    D_00206320.unk_18C = 0;
    D_00206320.unk_190 = 0;
    D_00206320.unk_194 = 0;
    D_00206320.unk_198 = 0;
    D_00206320.unk_1A4 = 0;
    D_00206320.unk_1A0 = 0;
    D_00206320.unk_1A8 = 0;
    D_00206320.unk_1AC = 0;
    D_00206320.unk_1B0 = 0;
    D_00206320.unk_1B4 = 0;
    D_00206320.unk_1B8 = 0;
    D_00206320.unk_1BC = 0;
    D_00206320.unk_1C0 = 0;
    D_00206320.unk_1C4 = 0;
    D_00206320.unk_1C8 = 0;
    D_00206320.unk_1CC = 0;
    D_00206320.unk_1C090 = 0;
    D_00206320.unk_1C094 = 0;
    D_00206320.unk_1C098 = 0;
    D_00206320.unk_1C09C = 0;
    D_00206320.unk_1C0A0 = 0;
    D_00206320.unk_1C0A4 = 0;
    D_00206320.unk_1C0A8 = 0;
}
