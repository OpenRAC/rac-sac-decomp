/* func_00194680 -- 208 bytes.
 *
 * A function of the boot executable at 0x00194680; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Command handler for a request of the other processor to read main memory. Takes
 * a reply packet, copies the client, the addresses and the size into it and sends
 * it together with the data. When this fails, an alarm repeats it after 0x800
 * ticks.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED4198.c.
 */

typedef struct {
    unsigned int header[4];
    unsigned int flags;             /* 0x10 */
    unsigned int self_address;      /* 0x14 */
    int request_id;                 /* 0x18 */
    void *client;                   /* 0x1C */
    union {                         /* 0x20: by command */
        struct {
            int source;
            int destination;
            int size;
        } data;
        struct {
            unsigned int command;
            int source;
            int destination;
            int size;
        } end;
        unsigned int words[8];
    } body;
} SifPacket;

struct SifRpcData;

extern SifPacket *func_00194500(struct SifRpcData *rpc);
extern SifPacket *func_00194530(struct SifRpcData *rpc, int packet);
extern int func_00194038(int command, void *packet, int packet_size,
                         int source, int destination, int size);
extern unsigned long func_00194640(int alarm, unsigned long time, unsigned long now, SifPacket *reply);
extern int func_0019C310(int time,
                         unsigned long (*function)(int, unsigned long, unsigned long, SifPacket *),
                         SifPacket *argument);

void func_00194680(SifPacket *request, struct SifRpcData *rpc)
{
    SifPacket *reply;

    if (request->flags & 4)
        reply = func_00194530(rpc, request->flags >> 16);
    else
        reply = func_00194500(rpc);
    reply->self_address = request->self_address;
    reply->client = request->client;
    reply->body.end.command = 0x8000000C;
    reply->body.end.source = request->body.data.source;
    reply->body.end.destination = request->body.data.destination;
    reply->body.end.size = request->body.data.size;
    if (func_00194038(0x80000008, reply, 0x40, request->body.data.source,
                      request->body.data.destination, request->body.data.size) == 0)
        func_0019C310(0x800, func_00194640, reply);
}
