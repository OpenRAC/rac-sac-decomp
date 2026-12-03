/* Run the existing handlers in their original order. */

extern unsigned int GADGET_SetCurrentGadgetLevel__FUiUi(unsigned int, unsigned int);
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int);

unsigned int GADGET_IncrCurrentGadgetLevel__FUi(unsigned int argument1)
{
    int value1;
    unsigned int value2;

    value1 = GADGET_GetCurrentPowerLevel__FUi(argument1);
    value2 = GADGET_SetCurrentGadgetLevel__FUiUi(argument1,(long)(value1 + 1));
    return value2;
}
