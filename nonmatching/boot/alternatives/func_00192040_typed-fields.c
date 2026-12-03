/* SCUS_976.23 0x00192040, sdk991111:-O2 -G0.
 * First differing byte at 0x00192054 (36 bytes linked).
 * The ring fields at offsets 4, 8 and 12 have the observed widths.
 * Revisit the order of these stores before trying another profile.
 */

/* Adapted from OpenRAC/rac2-decomp b56f1b617125, src/core/0011BAC8.c,
 * which credits OpenRAC/rac1-decomp src/core/00119868.c (GPL-3.0).
 */

struct TtyRing {
    int capacity;
    int count;
    char *read;
    char *write;
};

extern struct TtyRing D_0028F880;

struct TtyRing *func_00192040(int capacity) {
    struct TtyRing *ring = &D_0028F880;
    char *data = (char *)(ring + 1);

    ring->capacity = capacity;
    ring->read = data;
    ring->count = 0;
    ring->write = data;
    return ring;
}
