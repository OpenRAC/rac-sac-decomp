/* ONSCREENKEYBOARD_Update__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the on-screen keyboard state machine: state 1 latches a flag
 * byte once, state 2 moves the keyboard on to state 3.
 */

extern int D_FE_00108AE0;
extern unsigned char D_FE_00108AE4;
extern void ONSCREENKEYBOARD_NextState__F22eONSCREENKEYBOARDSTATE(int state);

void ONSCREENKEYBOARD_Update__Fv(void)
{
    int state = D_FE_00108AE0;

    switch (state) {
    case 1:
        if (D_FE_00108AE4 == 0)
            D_FE_00108AE4 = 1;
        break;
    case 2:
        ONSCREENKEYBOARD_NextState__F22eONSCREENKEYBOARDSTATE(3);
        break;
    case 0:
        break;
    }
}
