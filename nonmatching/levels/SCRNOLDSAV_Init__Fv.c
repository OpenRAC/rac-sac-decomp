/* SCRNOLDSAV_Init__Fv -- 100 bytes. LEVEL1.REL 0x0A0450 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x44; 3 of 25 words differ.
 * All calls match. In the final flag store, retail loads the constant 1
 * first and the address high half second, whereas the attempt loads the
 * address first and the constant second, so the base and value registers
 * are swapped. Register allocation / instruction order.
 *
 * Looks up three display strings, shows them in the diagnostic HUD dialog,
 * and sets the module's screen-active flag.
 *
 * Reopen with the flag store written directly as an assignment to the
 * global (no pointer local), or with the constant held in a local set
 * before the dialog call returns, to see whether the constant load is
 * hoisted.
 */
extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int mode, char *text, char *first_option, char *second_option);
extern int D_L01_00263694;

void SCRNOLDSAV_Init__Fv(void)
{
    char *text;
    char *first_option;
    char *second_option;
    int *flag;

    text = GetStr__Fi(0xB51);
    first_option = GetStr__Fi(0x3D5);
    second_option = GetStr__Fi(0x2DC);
    HUDDIAG_Show__FUiPcN21(3, text, first_option, second_option);
    flag = &D_L01_00263694;
    *flag = 1;
}
