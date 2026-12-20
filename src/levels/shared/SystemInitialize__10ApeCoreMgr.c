/* SystemInitialize__10ApeCoreMgr -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the boot banner and, unless the boot flag bit 33 is already set,
 * runs the PS2 startup helpers.
 */

extern void apePs2PrintBanner__Fv(void);
extern void func_FE_0A83D0(void);
extern void apePs2InitSnTools__Fv(void);
extern void apePs2CheckBootParams__Fv(void);
extern void apePs2ExceptionHandlerInit__Fv(void);
extern unsigned long long D_FE_00226958;

int SystemInitialize__10ApeCoreMgr(void)
{
    apePs2PrintBanner__Fv();
    if ((D_FE_00226958 & (1ULL << 33)) == 0) {
        func_FE_0A83D0();
        apePs2InitSnTools__Fv();
        apePs2CheckBootParams__Fv();
        apePs2ExceptionHandlerInit__Fv();
    }
    return 1;
}
