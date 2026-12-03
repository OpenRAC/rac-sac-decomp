/* Forward the operation to the existing handler. */

extern void SCRN_NOSCREEN_SetCbs__FPFv_bPFv_vT1(int, int, int);

void SCRN_NOSCREEN_Exit__Fv(void)
{
    SCRN_NOSCREEN_SetCbs__FPFv_bPFv_vT1(0, 0, 0);
}
