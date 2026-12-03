/* Forward the operation to the existing handler. */

extern void HUDDIAG_Show__FUiiiPcN23(int, unsigned long long, unsigned long long, int, unsigned int, unsigned int);

void HUDDIAG_Show__FUiPcN21(int argument1, int argument2, unsigned int argument3, unsigned int argument4)
{
    HUDDIAG_Show__FUiiiPcN23(argument1, 0xef, 0x87, argument2, argument3, argument4);
}
