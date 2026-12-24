/* CanalHelpTextManager_Init__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears two bytes of its state when the object is created for the first time and
 * lets the canal help text appear again.
 */

typedef struct HelpTextState {
    unsigned char unk_00;           /* 0x00 */
    unsigned char unk_01;           /* 0x01 */
} HelpTextState;

typedef struct Moby {
    char pad_00[0x58];
    HelpTextState *state;           /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);

int CanalHelpTextManager_Init__FP4Moby(Moby *self)
{
    HelpTextState *state = self->state;

    if (g_moby_firstInit) {
        state->unk_00 = 0;
        state->unk_01 = 0;
    }
    HUDHELP_ForgetHelpWasShown__Fi(-0x191);
    return 1;
}
