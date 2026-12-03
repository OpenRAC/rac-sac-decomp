extern unsigned char GLOBALVARS_GetTimingAces__Fv(void);
extern void GLOBALVARS_SetTimingAces__FUc(unsigned char value);

unsigned char GLOBALVARS_IncrementTimingAces__Fv(void)
{
    unsigned char count = GLOBALVARS_GetTimingAces__Fv();
    GLOBALVARS_SetTimingAces__FUc(count + 1);
    return GLOBALVARS_GetTimingAces__Fv();
}
