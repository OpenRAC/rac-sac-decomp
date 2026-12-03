extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int filter);
extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);

void SCRNDEFAULT_Update__Fv(void)
{
    if (CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4) & 0x10)
        PAUSEMODE_RequestPreviousPauseScreen__Fv();
}
