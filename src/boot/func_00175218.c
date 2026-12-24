/* func_00175218 -- 152 bytes.
 *
 * A function of the boot executable at 0x00175218; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Applies the corrections of one symbol: every entry whose selector matches
 * is passed to func_00175010 with the base value plus its own addend. Returns
 * 0 when a correction fails, otherwise 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E9B010.c.
 */

typedef struct DllFixup {
    void *site;
    unsigned int info;
    int addend;
} DllFixup;

extern int func_00175010(void *, unsigned int, unsigned int);

int func_00175218(const DllFixup *entries, unsigned int count,
                  unsigned int selector, unsigned int base)
{
    while (count--) {
        unsigned int info = entries->info;
        if ((info >> 8) == selector &&
            func_00175010(entries->site, info & 0xff,
                          base + entries->addend) == 0)
            return 0;
        ++entries;
    }
    return 1;
}
