/* HUDPROMQ_PauseModeKick__Fv -- 84 bytes. FE.REL 0x03B0A0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x22; 2 of 21 words differ.
 * Retail tests the current pause screen against 0x20 with an exclusive-or
 * followed by a branch on zero, while the attempt loads the constant into a
 * register and compares two registers. Everything else matches. Mismatch
 * class is the code form of an equality test.
 *
 * Kicks the pause-mode state machine: when the game is in the relevant mode
 * it pushes the pause screen unless that screen is already current;
 * otherwise it sets the pause mode directly.
 *
 * Reopen with the pause screen value declared as a narrower integer type or
 * an enum, since the exclusive-or form may depend on the operand's declared
 * type; the unsigned-return and local-variable forms were already tried.
 */
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);
extern void PAUSEMODE_PushAndRequestPauseScreen__F18ePAUSEMODE_SCREENS(int screen);
extern void PAUSEMODE_SetPauseMode__FUibT1(int mode, unsigned char flag, int a2);

void HUDPROMQ_PauseModeKick__Fv(void)
{
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        int screen = PAUSEMODE_GetCurrentPauseScreen__Fv();
        if (screen != 0x20) {
            PAUSEMODE_PushAndRequestPauseScreen__F18ePAUSEMODE_SCREENS(0x20);
        }
    } else {
        PAUSEMODE_SetPauseMode__FUibT1(0x20, 0, 0);
    }
}
