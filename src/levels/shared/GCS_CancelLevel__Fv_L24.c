/* Run the existing handlers in their original order. */

extern unsigned int PAUSEMODE_SetPauseMode__FUibT1(int, unsigned char, int);
extern void SCRNGALACTICMAP_SetLevelEnder__Fv(void);

unsigned int GCS_CancelLevel__Fv(void)
{
    unsigned int value1;

    SCRNGALACTICMAP_SetLevelEnder__Fv();
    value1 = PAUSEMODE_SetPauseMode__FUibT1(0xe,0,0);
    return value1;
}
