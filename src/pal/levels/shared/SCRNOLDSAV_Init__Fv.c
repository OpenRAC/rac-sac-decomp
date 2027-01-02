/* SCRNOLDSAV_Init__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Opens the old-save screen with its yes/no question and sets the first step.
 */

extern int D_L01_00263694;

extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int type, char *text, char *accept, char *cancel);

static __inline__ void SetStep(int step)
{
    D_L01_00263694 = step;
}

void SCRNOLDSAV_Init__Fv(void)
{
    char *text = GetStr__Fi(0xB62);
    char *accept = GetStr__Fi(0xA94);
    char *cancel = GetStr__Fi(0x71D);

    HUDDIAG_Show__FUiPcN21(3, text, accept, cancel);
    SetStep(1);
}
