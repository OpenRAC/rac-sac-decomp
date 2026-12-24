/* func_001752D0 -- 132 bytes.
 *
 * A function of the boot executable at 0x001752D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes every correction entry of one symbol to func_001752B0. Returns 0
 * when a call fails, otherwise 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E9B0C8.c.
 */

typedef struct DllFixup {
    void *site;
    unsigned int info;
    int addend;
} DllFixup;

extern int func_001752B0(void *site, unsigned int kind);

int func_001752D0(const DllFixup *entry, unsigned int count, unsigned int index)
{
    while (count-- != 0) {
        unsigned int selector = entry->info;

        if ((selector >> 8) == index &&
            func_001752B0(entry->site, selector & 0xff) == 0)
            return 0;
        ++entry;
    }
    return 1;
}
