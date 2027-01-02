/* Number of the level whose world the module loads. */
s32 hig_credits_start_level[2] = {
#include "data_inc/D_L32_00200B0C.inc"
};

/* Time at which the module was built, for the memory report. */
char hig_credits_build_time[16] = {
#include "data_inc/D_L32_00241D38.inc"
};

MobyTableEntry HIG_CREDITS_s_mobyTable[18] = {
#include "data_inc/HIG_CREDITS_s_mobyTable.inc"
};

s32 HIG_CREDITS_s_nMobyTableEntries[1] = {
#include "data_inc/HIG_CREDITS_s_nMobyTableEntries.inc"
};

char HIG_CREDITS_s_wadFilename[40] = {
#include "data_inc/HIG_CREDITS_s_wadFilename.inc"
};
