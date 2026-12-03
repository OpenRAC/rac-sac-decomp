/* Run the existing handlers in their original order. */

extern void HUDDIAG_Show__FUiPcN21(unsigned long long, unsigned long long, unsigned long long, unsigned long long);
extern int GetStr__Fi(int);

void SCRNCHALLMENU_ShowDialog__FUi(int argument1)
{
    int value1;
    int value2;
    int value3;

    value1 = GetStr__Fi(argument1);
    value2 = GetStr__Fi(0x2da);
    value3 = GetStr__Fi(0x2dc);
    HUDDIAG_Show__FUiPcN21(3,(long)value1,(long)value2,(long)value3);
}
