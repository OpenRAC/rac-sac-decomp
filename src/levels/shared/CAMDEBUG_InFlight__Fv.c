/* Test the pair of debug-camera flight states. */

extern unsigned int D_L01_24D1F0;

int CAMDEBUG_InFlight__Fv(void)
{
    return D_L01_24D1F0 - 1U < 2U;
}
