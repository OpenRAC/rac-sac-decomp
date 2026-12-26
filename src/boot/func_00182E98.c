/* func_00182E98 -- 184 bytes.
 *
 * A function of the boot executable at 0x00182E98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs when a disc read ends. It copies the unaligned first and last bytes,
 * which the I/O processor returned in a side buffer, to the read buffer
 * through both the cached and the uncached address, and then runs the drive
 * callback.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_sceCd_cd_read_intr.c.
 */

struct CdReadTail {
    int head_size;
    int tail_size;
    unsigned char *head_target;
    unsigned char *tail_target;
    unsigned char head[64];
    unsigned char tail[64];
};

extern int D_001CDAA0;
extern void _sceCd_cd_callback(int *function);

void func_00182E98(struct CdReadTail *argument)
{
    struct CdReadTail *done = (struct CdReadTail *)((unsigned int)argument | 0x20000000);
    unsigned char *cached;
    unsigned char *direct;
    int i;

    if (done->head_size > 0) {
        direct = (unsigned char *)((unsigned int)done->head_target | 0x20000000);
        cached = done->head_target;
        for (i = 0; i < done->head_size; i++)
            cached[i] = direct[i] = done->head[i];
    }
    if (done->tail_size > 0) {
        direct = (unsigned char *)((unsigned int)done->tail_target | 0x20000000);
        cached = done->tail_target;
        for (i = 0; i < done->tail_size; i++)
            cached[i] = direct[i] = done->tail[i];
    }
    _sceCd_cd_callback(&D_001CDAA0);
}
