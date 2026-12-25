/* func_00113A40 -- 84 bytes.
 *
 * A function of the boot executable at 0x00113A40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up a tag in the table of entries and returns the index of its entry.
 * Returns 0xFFFFFFFF for a zero tag and when no entry has the tag.
 */

typedef struct {
    unsigned int tag;
    const void *data;
} Entry;

extern unsigned int D_001B1AB0; /* number of entries in use */
extern Entry D_002864B0[];

unsigned int func_00113A40(unsigned int tag)
{
    unsigned int i;

    if (tag != 0) {
        for (i = 0; i < D_001B1AB0; i++) {
            if (D_002864B0[i].tag == tag)
                return i;
        }
    }
    return 0xFFFFFFFF;
}
