/* sceDmaWatch -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * In mode 1 reports whether the channel's memory address is still below the
 * watched address; otherwise waits on the channel through the helper and
 * returns zero.
 */

struct sceDmaChan {
    unsigned int chcr;           /* 0x00 */
    char pad_04[0xC];
    unsigned int madr;           /* 0x10 */
};

extern void func_FE_0C7F58(volatile struct sceDmaChan *d, void *addr, int count);

int sceDmaWatch(volatile struct sceDmaChan *d, void *addr, int mode, int count)
{
    int result;

    if (mode == 1) {
        result = d->madr < (unsigned int)addr;
    } else {
        func_FE_0C7F58(d, addr, count);
        result = 0;
    }
    return result;
}
