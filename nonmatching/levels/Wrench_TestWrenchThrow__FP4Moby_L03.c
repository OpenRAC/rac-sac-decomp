/* Wrench_TestWrenchThrow__FP4Moby -- 92 bytes. LEVEL3.REL 0x12B0F0 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x30; 5 of 23 words differ. The compiled body
 * is 88 bytes.
 * The checks and branches match up to the join after the bit test. Retail
 * computes the final comparison into the return register, copies it to a
 * second register, and returns through a shared epilogue whose delay slot
 * copies it back, which makes it one word longer and shifts the branch
 * distances. The attempt computes the comparison into the other register
 * and uses a single copy in the delay slot. Control-flow and register-copy
 * class.
 *
 * Decides whether a wrench throw is allowed for a moby. It is refused for a
 * null moby, when a flag bit in the owner's entry is set, when the moby is
 * active, or when the state field of that entry is 0x37; otherwise it
 * returns whether a pending value field is zero.
 *
 * Reopen with the final comparison assigned to a separate local that is
 * returned from a single exit, or written as a conditional expression, to
 * reproduce the extra copy and the shared epilogue.
 */
int Wrench_TestWrenchThrow__FP4Moby(char *moby)
{
    char *owner;
    char *entry;
    int result;

    if (moby == 0)
        return 0;
    owner = *(char **)(moby + 0x58);
    entry = *(char **)owner;
    if ((*(unsigned long long *)(entry + 0x260) &
         0x0200000000000000ULL) != 0)
        return 0;
    result = 0;
    if (*(unsigned char *)(moby + 0x46) == 0) {
        if (*(int *)(entry + 0x3BC) != 0x37)
            result = (*(int *)(owner + 0xDC) == 0);
    }
    return result;
}
