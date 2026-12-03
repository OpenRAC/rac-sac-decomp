/* Advance an active keyboard to its abort state. */

extern int D_FE_108AE0;
extern void ONSCREENKEYBOARD_NextState__F22eONSCREENKEYBOARDSTATE(int state);

void ONSCREENKEYBOARD_Abort__Fv(void)
{
    if (D_FE_108AE0 == 1)
        ONSCREENKEYBOARD_NextState__F22eONSCREENKEYBOARDSTATE(2);
}
