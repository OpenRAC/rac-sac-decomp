/* OperaHelp_NotifyFakeDamQwarkWasHit__Fv -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reacts to a hit on the fake dam Qwark in the first verse: restarts the help
 * timer and, at most every ten seconds, shows the help about it again.
 */

typedef struct OperaHelpState {
    int shownHelp;                  /* 0x00 */
    float timeSinceHit;             /* 0x04 */
    float delay;                    /* 0x08 */
    float timer;                    /* 0x0C */
} OperaHelpState;

typedef struct Moby {
    char pad_00[0x58];
    OperaHelpState *state;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

/* The holder of the help object of the level. */
typedef struct MobyRef {
    Moby *moby;                     /* 0x00 */
} MobyRef;

extern MobyRef D_L18_00214248;

#define FAKE_QWARK_HELP (-0x98)

extern int OperaController_GetCurrentVerse__Fv(void);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

void OperaHelp_NotifyFakeDamQwarkWasHit__Fv(void)
{
    if (D_L18_00214248.moby != 0) {
        OperaHelpState *state = D_L18_00214248.moby->state;

        if (OperaController_GetCurrentVerse__Fv() == 0) {
            D_L18_00214248.moby->timer = 15.0f;
            if (state->timeSinceHit >= 10.0f && !HUDHELP_IsHelpShowing__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(FAKE_QWARK_HELP);
                HUDHELP_showHelp__FPCciUibT3(0, FAKE_QWARK_HELP, 0xFFFFFFFF, 1, 0);
                state->timeSinceHit = 0.0f;
            }
        }
    }
}
