/* Lvl03Salad_Init__FP4Moby -- 68 bytes. LEVEL7.REL 0x0F0CD8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 5 of 17 words differ.
 * The compiled code uses the opposite branch sense and lays the two
 * outcomes out in a different order. Retail branches on a zero result,
 * loads the constant into $v1 early, and puts the byte store in the branch
 * delay slot of the jump over the failure path. The attempt branches on a
 * nonzero result and puts the zero return first. This is a branch layout
 * and result-register difference; the prologue and the call match.
 *
 * Initializes the moby link held in the object's link field. On success it
 * writes a state byte of 0x28 into the object and returns 1; otherwise it
 * returns 0.
 *
 * Reopen with a single-exit form (a result local set to 0, set to 1 inside
 * the success branch, returned at the end), or with the link call's return
 * type declared as a char or bool type instead of unsigned int. Either
 * might flip the branch sense and move the store into the delay slot.
 */
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *link, int allow_missing);

int Lvl03Salad_Init__FP4Moby(char *self)
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(*(void **)(self + 0x54), 0)) {
        self[0x76] = 0x28;
        return 1;
    }
    return 0;
}
