/* Run the existing handlers in their original order. */

extern void HUDDIAG_Show__FUiPcN21(unsigned long long, unsigned long long, unsigned long long, unsigned long long);
extern void HUDDIAG_ShowFor__FUi(unsigned int);
extern int GetStr__Fi(int);

void SCRNMP_IGSAVE_ShowAutoSavePrompt__Fv(void)
{
    int value1;

    value1 = GetStr__Fi(0x63b);
    HUDDIAG_Show__FUiPcN21(0,(long)value1,0,0);
    HUDDIAG_ShowFor__FUi(0x5a);
}
