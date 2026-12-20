/* sceDmaSync -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * In polling mode returns the channel's busy bit; otherwise waits for the
 * channel transfer to finish and returns 0.
 */

typedef struct sceDmaChan {
    unsigned int chcr;              /* 0x00 */
} sceDmaChan;

extern void func_FE_0C7EE8(sceDmaChan *d);

int sceDmaSync(sceDmaChan *d, int mode, int timeout)
{
    int result;

    if (mode == 1) {
        result = (d->chcr >> 8) & 1;
    } else {
        func_FE_0C7EE8(d);
        result = 0;
    }
    return result;
}
