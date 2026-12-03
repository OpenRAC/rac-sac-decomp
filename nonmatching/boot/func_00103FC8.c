/* SCUS_976.23 0x00103FC8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00103FD0 (36 bytes linked). Recheck accesses and
 * their order before retrying.
 */

extern const unsigned char D_00206320[];

int func_00103FC8(int index)
{
    const unsigned char *state = D_00206320;
    const unsigned char *entry = state + index;

    if (state == 0)
        return 0;
    return entry[0x11A0] & 1;
}
