/* Electric_Init__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the table of 64 electric effects and marks every entry unused.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_06DE30.c.
 */

extern char D_L03_003DDF60[];
extern void *memset(void *, int, unsigned int);

void Electric_Init__Fv(void)
{
    char *entry;
    unsigned int index;

    memset(D_L03_003DDF60, 0, 0xF00);
    entry = D_L03_003DDF60 + 0x30;
    index = 0;
    do {
        *entry = -2;
        ++index;
        entry += 0x3C;
    } while (index < 64);
}
