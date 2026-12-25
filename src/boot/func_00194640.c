/* func_00194640 -- 64 bytes.
 *
 * A function of the boot executable at 0x00194640; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Alarm function: tries again to send the reply to a data request. Returns 0 when
 * it was sent and 0x800, the time to the next attempt, otherwise.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED4158.c.
 */

typedef struct {
    unsigned int header[4];
    unsigned int flags;             /* 0x10 */
    unsigned int self_address;      /* 0x14 */
    int request_id;                 /* 0x18 */
    void *client;                   /* 0x1C */
    unsigned int command;           /* 0x20 */
    int source;                     /* 0x24 */
    int destination;                /* 0x28 */
    int size;                       /* 0x2C */
} SifEndPacket;

extern int func_00194038(int command, void *packet, int packet_size,
                         int source, int destination, int size);

unsigned long func_00194640(int alarm, unsigned long time, unsigned long now, SifEndPacket *reply)
{
    if (func_00194038(0x80000008, reply, 0x40, reply->source,
                      reply->destination, reply->size) != 0)
        return 0;
    return 0x800;
}
