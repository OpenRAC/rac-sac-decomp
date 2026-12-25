/* func_0019CC00 -- 48 bytes.
 *
 * A function of the boot executable at 0x0019CC00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes one entry of the address translation table through a system call.
 * Only the entries 13 to 47 may be changed; any other index returns -1.
 * The four values after the index are passed on unchanged.
 */

extern int func_0019CBF0(int index, unsigned int page_mask, unsigned int entry_hi,
                         unsigned int entry_lo0, unsigned int entry_lo1);

int func_0019CC00(int index, unsigned int page_mask, unsigned int entry_hi,
                  unsigned int entry_lo0, unsigned int entry_lo1) {
    if (index < 13 || index > 47) {
        return -1;
    }
    return func_0019CBF0(index, page_mask, entry_hi, entry_lo0, entry_lo1);
}
