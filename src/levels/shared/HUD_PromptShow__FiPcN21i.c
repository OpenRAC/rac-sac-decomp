/* Forward the operation to the existing handler. */

extern void HUD_PromptShow__FissPcN23i(unsigned int, unsigned long long, unsigned long long, int, unsigned long long, unsigned long long, unsigned int);

void HUD_PromptShow__FiPcN21i(unsigned int argument1, int argument2, unsigned long long argument3, unsigned long long argument4, unsigned int argument5)
{
    HUD_PromptShow__FissPcN23i(argument1, 0xef, 0x87, argument2, argument3, argument4, argument5);
}
