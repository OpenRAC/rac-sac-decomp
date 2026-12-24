/* func_00195120 -- 452 bytes.
 *
 * A function of the boot executable at 0x00195120; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs the registered function of one remote-call server and returns its
 * result to the other processor. It writes back the data cache for the
 * argument and result buffers, takes a reply packet with interrupts disabled,
 * and then either sends the result with a command, retrying until it is
 * accepted, or queues one or two DMA transfers, waiting for a countdown
 * between failed attempts.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifExecRequest.c.
 */

typedef void *(*SifRpcFunction)(int procedure, void *buffer, int size);

typedef struct SifServer {
    unsigned int service_id;       /* 0x00 */
    SifRpcFunction function;       /* 0x04 */
    void *buffer;                  /* 0x08 */
    int size;                      /* 0x0C */
    unsigned int pad10[3];
    void *client;                  /* 0x1C */
    void *reply_address;           /* 0x20 */
    int procedure;                 /* 0x24 */
    void *receive;                 /* 0x28 */
    int receive_size;              /* 0x2C */
    int send_command;              /* 0x30 */
    unsigned int packet_flags;     /* 0x34 */
} SifServer;

typedef struct SifReplyPacket {
    unsigned int header[4];
    unsigned int flags;            /* 0x10 */
    unsigned int self_address;     /* 0x14 */
    int request_id;                /* 0x18 */
    void *client;                  /* 0x1C */
    unsigned int command;          /* 0x20 */
    unsigned int pad24[7];
} SifReplyPacket;

typedef struct SifDmaTransfer {
    unsigned int source;
    unsigned int dest;
    unsigned int size;
    unsigned int attributes;
} SifDmaTransfer;

typedef struct SifRpcData SifRpcData;

extern SifRpcData D_002917C0;
extern SifReplyPacket *func_00194500(SifRpcData *rpc);
extern SifReplyPacket *func_00194530(SifRpcData *rpc, int packet);
extern void func_001941C0(void *start, int size);
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern int func_00193FF8(int command, void *packet, int packet_size, void *source, void *dest, int size);
extern int func_00193A50(SifDmaTransfer *transfer, int count);

void func_00195120(SifServer *server)
{
    SifDmaTransfer transfer[2];
    SifReplyPacket *packet;
    void *reply;
    int size;
    int count;
    int sent;
    int i;

    size = 0;
    reply = server->function(server->procedure, server->buffer, server->size);
    if (reply != 0)
        size = server->receive_size;
    if (server->size > 0)
        func_001941C0(server->buffer, server->size);
    if (size > 0)
        func_001941C0(reply, size);

    func_0019A4F0();
    if (server->packet_flags & 4)
        packet = func_00194530(&D_002917C0, server->packet_flags >> 16);
    else
        packet = func_00194500(&D_002917C0);
    func_0019A540();

    packet->command = 0x8000000A;
    packet->client = server->client;
    if (server->send_command) {
        while (func_00193FF8(0x80000008, packet, 0x40, reply, server->receive, size) == 0)
            ;
        return;
    }
    packet->request_id = 0;
    packet->flags = 0;
    count = 0;
    if (size > 0) {
        transfer[count].source = (unsigned int)reply;
        transfer[count].dest = (unsigned int)server->receive;
        transfer[count].size = size;
        transfer[count].attributes = 0;
        count++;
    }
    transfer[count].source = (unsigned int)packet;
    transfer[count].dest = (unsigned int)server->reply_address;
    transfer[count].size = 0x40;
    transfer[count].attributes = 0;
    count++;
    do {
        sent = func_00193A50(transfer, count);
        if (sent == 0) {
            for (i = 0x100000; i-- != 0;)
                ;
        }
    } while (sent == 0);
}
