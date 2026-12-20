/* MobyFlame_CanBurn__FP4Moby -- 72 bytes. LEVEL1.REL 0x128BD0 (19 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x24; 5 of 18 words differ. The compiled body
 * is 68 bytes.
 * Branch structure matches, but retail holds the result in a different
 * argument-class register and copies it into the return register at the
 * end, producing one more instruction and a branch distance that differs by
 * one. The compiled code builds the result directly in a different
 * temporary and moves it once. This is a register allocation difference of
 * the result variable.
 *
 * Reports whether a flame moby can burn: its target must not carry the
 * blocking flag bits, the moby must have a nonzero field at 0x48, and its
 * state flags must match one exact bit pattern after masking.
 *
 * Reopen with the result expressed as the function's direct return
 * expression using a conditional on the nonzero field, or with a plain int
 * result, so the compiler allocates the result temp the way retail does and
 * emits the extra copy.
 */
long long MobyFlame_CanBurn__FP4Moby(char *moby)
{
    char *context;
    char *target;
    long long result;

    context = *(char **)(moby + 0x40);
    target = *(char **)(context + 0x10);

    if ((*(unsigned int *)(target + 0x3C) & 0x2002) != 0) {
        return 0;
    }
    result = 0;
    if (*(int *)(moby + 0x48) != 0) {
        result = (*(unsigned int *)(moby + 0x64) & 0x4007) == 1;
    }
    return result;
}
