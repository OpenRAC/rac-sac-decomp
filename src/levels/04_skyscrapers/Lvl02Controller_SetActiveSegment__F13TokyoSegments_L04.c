/* Run the existing handlers in their original order. */

extern void LEVEL_RequestRestart__Fv(void);
extern void GLOBAL_SetFlag__FUiUcUc(int, unsigned char, unsigned char);

void Lvl02Controller_SetActiveSegment__F13TokyoSegments(unsigned char argument1)
{
    GLOBAL_SetFlag__FUiUcUc(0xa9,argument1,0xff);
    LEVEL_RequestRestart__Fv();
}
