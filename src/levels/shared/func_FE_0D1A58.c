/* func_FE_0D1A58 -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a memory card read. Copies the unaligned first and last bytes from the
 * reply to the read target, through both the cached and the uncached address, and
 * signals the semaphore that the wait function of the library waits for.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC4198.c.
 */

struct CardReadTail {
    int head_size;
    int tail_size;
    unsigned char *head_target;
    unsigned char *tail_target;
    unsigned char head[64];
    unsigned char tail[64];
};

extern int D_FE_0010A908;
extern int iSignalSema(int);

void func_FE_0D1A58(void *argument)
{
    struct CardReadTail *done = (struct CardReadTail *)((unsigned int)argument | 0x20000000);
    unsigned char *cached;
    unsigned char *direct;
    int i;

    if (done->head_size != 0) {
        cached = done->head_target;
        direct = (unsigned char *)((unsigned int)cached | 0x20000000);
        for (i = 0; i < done->head_size; i++)
            *direct++ = *cached++ = done->head[i];
    }
    if (done->tail_size != 0) {
        cached = done->tail_target;
        direct = (unsigned char *)((unsigned int)cached | 0x20000000);
        for (i = 0; i < done->tail_size; i++)
            *direct++ = *cached++ = done->tail[i];
    }
    iSignalSema(D_FE_0010A908);
}
