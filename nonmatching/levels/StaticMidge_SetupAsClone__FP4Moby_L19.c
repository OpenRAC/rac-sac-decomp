/* StaticMidge_SetupAsClone__FP4Moby -- 72 bytes. LEVEL19.REL 0x10EDD8 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xC; 2 of 18 words differ.
 * The differing instructions are swapped: retail materialises the constant
 * zero third argument first and computes the position-pointer argument
 * afterwards, while the compiled code computes the pointer first.
 * Everything else, including the stores, matches. Mismatch class:
 * instruction scheduling of argument setup.
 *
 * Snaps the midge's position to a valid point on its navigation data, then
 * marks its clone state in the sub-object with a mode word and a flag byte.
 *
 * Reopen with the moby given its real typed layout and the position passed
 * as the address of a typed member (and the third argument as a typed null
 * pointer), as a typed source may order the argument setup the way retail
 * does.
 */
extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *nav, void *pos, unsigned char *moved, unsigned int flags);

void StaticMidge_SetupAsClone__FP4Moby(char *moby)
{
    unsigned char *sub;
    void *nav;

    nav = *(void **)(moby + 0x54);
    sub = *(unsigned char **)(moby + 0x58);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, moby + 0x30, 0, 4);
    *(int *)(sub + 0x30) = 3;
    sub[0x214] = 1;
}
