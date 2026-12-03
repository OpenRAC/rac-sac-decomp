/* Increase the timing difficulty up to its upper bound. */

struct GlobalState {
    unsigned char prefix[0x4AC];
    unsigned char timingDifficulty;
};

extern struct GlobalState *D_FE_0F04D8;

void GLOBALVARS_IncrementGlobalTimingDifficulty__Fv(void)
{
    if (D_FE_0F04D8->timingDifficulty < 4)
        ++D_FE_0F04D8->timingDifficulty;
}
