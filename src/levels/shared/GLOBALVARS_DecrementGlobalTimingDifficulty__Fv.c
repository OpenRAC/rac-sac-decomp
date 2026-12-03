struct GlobalTiming {
    unsigned char reserved[0x4AC];
    unsigned char difficulty;
};

extern struct GlobalTiming *D_FE_0F04D8;

void GLOBALVARS_DecrementGlobalTimingDifficulty__Fv(void)
{
    unsigned char difficulty = D_FE_0F04D8->difficulty;
    if (difficulty != 0)
        D_FE_0F04D8->difficulty = difficulty - 1;
}
