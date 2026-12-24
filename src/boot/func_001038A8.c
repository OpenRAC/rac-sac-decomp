/* func_001038A8 -- 308 bytes.
 *
 * A function of the boot executable at 0x001038A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Per-frame update of the state machine: calls the handler of the current
 * state, then func_00103DA0 to carry out a requested change. In state 4 a set
 * bit 36 of the flags clears bit 35 and requests state 5. In states 0 and 5 a
 * nonzero word at 0x28 is served first (func_00100990 is called, the word is
 * cleared and state 3 is requested), a set bit 36 is cleared and func_00190C80
 * called, and func_00100A18 is called last. The executable passes 0 to
 * func_00100328, whose body is empty.
 */

typedef struct {
    char pad_00[0x28];
    int pending;                /* 0x28 */
    char pad_2C[0x0C];
    unsigned long long flags;   /* 0x38 */
} State;

extern State D_00206320;
extern void func_00100328(int unused);
extern int func_001039F0(void);
extern void func_001039E0(int value);
extern void func_00103A00(void);
extern void func_00103A20(void);
extern void func_00103A40(void);
extern void func_00103AD8(void);
extern void func_00100990(void);
extern int func_00100A18(void);
extern int func_00190C80(void);
extern void func_00103DA0(void);

static __inline__ unsigned long long FlagBit(unsigned long long flags, int bit)
{
    return (flags >> bit) & 1;
}

void func_001038A8(void)
{
    func_00100328(0);
    switch (func_001039F0()) {
    case 1:
        func_00103A00();
        break;
    case 2:
        func_00103A20();
        break;
    case 3:
        func_00103A40();
        break;
    case 4:
        func_00103AD8();
        if (FlagBit(D_00206320.flags, 36)) {
            D_00206320.flags &= ~(1LL << 35);
            func_001039E0(5);
        }
        break;
    case 0:
    case 5:
        if (D_00206320.pending != 0) {
            func_00100990();
            D_00206320.pending = 0;
            func_001039E0(3);
        }
        if (FlagBit(D_00206320.flags, 36)) {
            D_00206320.flags &= ~(1LL << 36);
            func_00190C80();
        }
        func_00100A18();
        break;
    }
    func_00103DA0();
}
