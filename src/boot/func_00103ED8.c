/* func_00103ED8 -- 76 bytes.
 *
 * A function of the boot executable at 0x00103ED8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * When the global word D_001AAE30 is zero, sets flag 0x20 of the global state,
 * calls func_00100330, whose body is empty, and sets the word to 1.
 */

typedef struct {
    int unk_00;
    int level;                  /* 0x04 */
    int previous_level;         /* 0x08 */
    char pad_0C[0x0C];
    int level_state;            /* 0x18 */
    char pad_1C[0x14];
    int flags;                  /* 0x30 */
} Globals;

extern Globals D_00206320;
extern int D_001AAE30;
extern void func_00100330(void);

void func_00103ED8(void)
{
    if (D_001AAE30 == 0) {
        D_00206320.flags |= 0x20;
        func_00100330();
        D_001AAE30 = 1;
    }
}
