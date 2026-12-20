/* func_FE_03EB10 -- 180 bytes. FE.REL 0x03EB10 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x24; 6 of 45 words differ.
 * Scheduling and conditional-move selection. Retail loads the constant for
 * the first string id into a saved register before finishing the low half
 * of the menu object's address, while the compiled code finishes the
 * address first. In the second and third entries retail starts from the
 * first id and swaps in the second with a move-on-zero, whereas the
 * compiled code starts from the second id and swaps with a move-on-nonzero,
 * so the condition polarity and which constant is the default are inverted.
 *
 * Refreshes three pause-menu text entries. For each one it picks one of two
 * string ids based on a flag word in the global game-vars block and calls
 * the menu text setter on a shared menu object.
 *
 * Reopen by changing only the second and third entries. The attempt writes
 * them as a zero test that assigns the second id over a first-id default,
 * and the compiler still inverted that. Try the same selection as a
 * conditional expression of the form zero-test ? second id : first id,
 * which the attempt does not yet use, and check whether the zero-test
 * conditional move comes out with the first id as the default. The first
 * entry already matches and should stay as written.
 */
extern char *pGV;
extern char D_FE_00107D10[];

extern int PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(void *self, unsigned int i, int stride, int value, int flag);

void func_FE_03EB10(void)
{
    int value;

    value = 0x2A3;
    if (*(int *)(pGV + 0x0C) != 0) {
        value = 0x2A2;
    }
    PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(D_FE_00107D10, 0, 1, value, 0);

    value = 0x2A2;
    if (*(int *)(pGV + 0x18) == 0) {
        value = 0x2A3;
    }
    PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(D_FE_00107D10, 3, 1, value, 0);

    value = 0x2A2;
    if (*(int *)(pGV + 0x10) == 0) {
        value = 0x2A3;
    }
    PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(D_FE_00107D10, 4, 1, value, 0);
}
