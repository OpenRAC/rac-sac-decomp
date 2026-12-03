extern unsigned char GLOBALVARS_GetTimingLosses__Fv(void);
extern void GLOBALVARS_SetTimingLosses__FUc(unsigned char value);

unsigned char GLOBALVARS_IncrementTimingLosses__Fv(void)
{
    unsigned char count = GLOBALVARS_GetTimingLosses__Fv();
    GLOBALVARS_SetTimingLosses__FUc(count + 1);
    return GLOBALVARS_GetTimingLosses__Fv();
}
