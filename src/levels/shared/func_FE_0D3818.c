/* func_FE_0D3818 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the handler of SIF command 0x80000012 with interrupts disabled,
 * then sets the ready flag.
 */

extern int D_FE_0010AA64;
extern int D_FE_0010AA88;
extern void D_FE_000D37C0();
extern int DIntr(void);
extern int EIntr(void);
extern void sceSifAddCmdHandler(unsigned int, void (*)(), void *);

int func_FE_0D3818(void)
{
    int enabled;

    D_FE_0010AA64 = 1;
    enabled = DIntr();
    sceSifAddCmdHandler(0x80000012, D_FE_000D37C0, 0);
    if (enabled) {
        EIntr();
    }
    D_FE_0010AA64 = 0;
    D_FE_0010AA88 = 1;
    return 1;
}
