/* Run the existing handlers in their original order. */

extern unsigned int Tim2LoadImage__FP18TIM2_PICTUREHEADERUi(int, unsigned int);
extern unsigned int Tim2LoadClut__FP18TIM2_PICTUREHEADERUi(int, unsigned int);

unsigned int Tim2LoadPicture__FP18TIM2_PICTUREHEADERUiUi(int argument1, unsigned int argument2, unsigned int argument3)
{
    unsigned int value1;

    value1 = Tim2LoadImage__FP18TIM2_PICTUREHEADERUi(argument1,argument2);
    Tim2LoadClut__FP18TIM2_PICTUREHEADERUi(argument1,argument3);
    return value1;
}
