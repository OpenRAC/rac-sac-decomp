/* func_00193988 -- 200 bytes.
 *
 * A function of the boot executable at 0x00193988; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts a list of transfers to the other processor and adds one more transfer
 * that sends a fixed 16-byte command packet to its command buffer. Uses the
 * system call for interrupt handlers when the last argument is not 0. Returns
 * the transfer number, or 0 when the list has more than 31 entries.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED34B8.c.
 */

typedef struct {
    unsigned int source;
    unsigned int destination;
    unsigned int size;
    unsigned int mode;
} SifDmaTransfer;

typedef struct {
    void *packet;
    void *unk4;
    void *remote_buffer;            /* 0x08 */
} SifCommandState;

extern SifCommandState D_0028FD98;
extern const unsigned int D_00205800[4];
extern void *func_00184704(void *destination, const void *source, unsigned int size);
extern int func_00191120(void *transfers, int count);
extern int func_00191130(void *transfers, int count);

int func_00193988(SifDmaTransfer *transfers, int count, int in_interrupt)
{
    SifDmaTransfer list[32];

    if (count < 32) {
        func_00184704(list, transfers, count * sizeof(SifDmaTransfer));
        list[count].source = (unsigned int)D_00205800;
        list[count].destination = (unsigned int)D_0028FD98.remote_buffer;
        list[count].size = 0x10;
        list[count].mode = 0x44;
        count++;
        if (in_interrupt == 0)
            return func_00191120(list, count);
        return func_00191130(list, count);
    }
    return 0;
}
