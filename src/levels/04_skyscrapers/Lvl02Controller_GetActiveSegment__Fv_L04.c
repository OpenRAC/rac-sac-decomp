/* Forward the operation to the existing handler. */

extern unsigned char GLOBAL_GetFlag__FUiUc(int, unsigned char);

unsigned char Lvl02Controller_GetActiveSegment__Fv(void)
{
    return GLOBAL_GetFlag__FUiUc(0xa9, 0xff);
}
