/* Copy__15AglMaterialAnimRC15AglMaterialAnim -- 104 bytes. FE.REL 0x06D9C0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 4 of 26 words differ.
 * Loop shape and calls match, but the two channel base pointers are
 * assigned to each other's callee-saved registers. Retail keeps the
 * destination channel in the first and the source channel in the second;
 * the attempt does the reverse, and the argument setup for the call swaps
 * accordingly. Register allocation mismatch.
 *
 * Copy routine for a material animation: copies the header fields, then
 * copies each of its three animation channels by calling the channel copy
 * routine.
 *
 * Reopen with the channel pointers declared or incremented in the other
 * order, or with the loop indexing a typed channel array in the destination
 * and source objects rather than advancing two raw pointers, so the
 * destination is allocated first.
 */
extern void Copy__22AglMaterialAnimChannelRC22AglMaterialAnimChannel(void *dst, const void *src);
void Copy__15AglMaterialAnimRC15AglMaterialAnim(void *self, const void *src)
{
    char *dst = (char *)self;
    const char *s = (const char *)src;
    char *dch;
    const char *sch;
    unsigned int i;

    *(int *)dst = *(const int *)s;
    dst[4] = s[4];
    dch = dst + 8;
    sch = s + 8;
    for (i = 0; i < 3; i++) {
        Copy__22AglMaterialAnimChannelRC22AglMaterialAnimChannel(dch, sch);
        dch += 0x30;
        sch += 0x30;
    }
}
