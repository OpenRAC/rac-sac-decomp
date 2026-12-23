/* _sceCd_cd_read_intr -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the unaligned head and tail of a CD read to the caller's buffer, through
 * the uncached and the cached address, then runs the read callback.
 */

typedef struct {
    int size1;                          /* 0x00 */
    int size2;                          /* 0x04 */
    unsigned char *dest1;               /* 0x08 */
    unsigned char *dest2;               /* 0x0C */
    unsigned char buf1[0x40];           /* 0x10 */
    unsigned char buf2[0x40];           /* 0x50 */
} CdReadIntrData;

#define UNCACHED(p) ((unsigned int)(p) | 0x20000000)

extern int sceCdCbfunc_num;
extern void _sceCd_cd_callback(void *data);

void _sceCd_cd_read_intr(void *data)
{
    CdReadIntrData *d = (CdReadIntrData *)UNCACHED(data);
    int i;

    if (d->size1 > 0) {
        unsigned char *dest;
        unsigned char *udest;

        dest = d->dest1;
        udest = (unsigned char *)UNCACHED(dest);
        for (i = 0; i < d->size1; i++) {
            dest[i] = udest[i] = d->buf1[i];
        }
    }
    if (d->size2 > 0) {
        unsigned char *dest;
        unsigned char *udest;

        dest = d->dest2;
        udest = (unsigned char *)UNCACHED(dest);
        for (i = 0; i < d->size2; i++) {
            dest[i] = udest[i] = d->buf2[i];
        }
    }
    _sceCd_cd_callback(&sceCdCbfunc_num);
}
