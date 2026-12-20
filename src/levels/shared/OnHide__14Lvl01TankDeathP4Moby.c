/* OnHide__14Lvl01TankDeathP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the hidden moby's slot index is valid, releases its 0x20-byte table
 * entry (decrementing the owner's active count if the entry was in use)
 * and clears the entry.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_16F220.c
 * (slot release shape).
 */

extern void *memset(void *p, int v, unsigned int n);

void OnHide__14Lvl01TankDeathP4Moby(void *self, char *moby)
{
    char *state = *(char **)(moby + 0x58);
    char *other = *(char **)(moby + 0x54);
    unsigned char index = *(unsigned char *)(state + 0x2E3);
    char *owner = *(char **)(other + 0x38);
    char *table;
    char *entry;

    if (index != 0xFF) {
        table = *(char **)(owner + 0x58);
        entry = table + (index << 5);
        if (*(unsigned short *)(entry + 0x1A) & 1) {
            (*(unsigned char *)(table + 0x194))--;
        }
        memset(entry, 0, 0x20);
    }
}
