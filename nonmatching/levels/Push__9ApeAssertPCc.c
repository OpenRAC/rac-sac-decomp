/* Push__9ApeAssertPCc -- 84 bytes. FE.REL 0x099E10 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2C; 2 of 21 words differ.
 * The compiler folds the constant 4 (the entry data offset after the count)
 * into the table base displacement, while retail adds 4 to the scaled index
 * first and then adds the base. The address-forming instructions around the
 * call setup are in the opposite order. The class is operand grouping and
 * constant folding of the address.
 *
 * Appends a message to a fixed table of eight 128-byte entries, copying it
 * with a terminated bounded string copy when fewer than eight are in use,
 * then increments the entry count.
 *
 * Reopen with the table modelled as a struct holding the count followed by
 * an array of 128-byte entries (or an entry pointer computed as a separate
 * step) so the +4 is applied to the index before the base is involved,
 * rather than hand-subtracting from the base address.
 */
extern int D_FE_00229210;

void StrncpyTerm__9ApeStringPcPCci(char *dst, const char *src, int n);

void Push__9ApeAssertPCc(const char *msg)
{
    int count = D_FE_00229210;

    if (count < 8) {
        char *table = (char *)&D_FE_00229210 - 0x6DF0;
        StrncpyTerm__9ApeStringPcPCci(((count << 7) + 4) + table, msg, 0x80);
    }
    D_FE_00229210++;
}
