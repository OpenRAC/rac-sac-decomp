/* func_001948B8 -- 348 bytes.
 *
 * A function of the boot executable at 0x001948B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds a registered server: searches the server lists of all receive queues
 * for a service id and returns the matching record or null.
 *
 * The second function is an alarm function that tries again to send the reply
 * to a bind request; it returns 0 when it was sent and otherwise 0x800, the
 * time to the next attempt. The third one handles a bind request: it looks up
 * the service and replies with the address of its server record and buffer, or
 * with zeros when it does not exist, and starts the alarm when the reply
 * cannot be sent.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED4270.c,
 * src/boot/func_01ED42C0.c and src/boot/func_01ED4300.c.
 */

struct SifServer {
    unsigned int service_id;
    void *function;
    void *buffer;                   /* 0x08 */
    unsigned char reserved[0x2C];
    struct SifServer *link;         /* 0x38 */
};

struct SifQueue {
    unsigned char reserved[8];
    struct SifServer *head;
    unsigned char tail[8];
    struct SifQueue *link;
};

struct SifRpcData {
    unsigned char reserved[0x28];
    struct SifQueue *head;
};

struct SifServer *func_001948B8(unsigned int service_id, struct SifRpcData *root)
{
    struct SifQueue *queue = root->head;

    while (queue) {
        struct SifServer *server = queue->head;

        while (server) {
            if (server->service_id == service_id)
                return server;
            server = server->link;
        }
        queue = queue->link;
    }
    return 0;
}

extern int func_00194038(int command, void *packet, int packet_size,
                          void *source, void *destination, int size);

unsigned long func_00194908(int alarm, unsigned long time, unsigned long now, void *reply)
{
    if (func_00194038(0x80000008, reply, 0x40, 0, 0, 0) != 0)
        return 0;
    return 0x800;
}

typedef struct {
    unsigned int header[4];
    unsigned int flags;             /* 0x10 */
    unsigned int self_address;      /* 0x14 */
    int request_id;                 /* 0x18 */
    void *client;                   /* 0x1C */
    union {                         /* 0x20: by command */
        struct {
            int service;
        } bind;
        struct {
            unsigned int command;
            struct SifServer *server;
            void *buffer;
        } bound;
        unsigned int words[8];
    } body;
} SifPacket;

extern SifPacket *func_00194500(struct SifRpcData *rpc);
extern int func_0019C310();

void func_00194948(SifPacket *request, struct SifRpcData *rpc)
{
    SifPacket *reply = func_00194500(rpc);
    struct SifServer *server;

    reply->self_address = request->self_address;
    reply->client = request->client;
    reply->body.bound.command = 0x80000009;
    server = func_001948B8(request->body.bind.service, rpc);
    if (server == 0) {
        reply->body.bound.server = 0;
        reply->body.bound.buffer = 0;
    } else {
        reply->body.bound.server = server;
        reply->body.bound.buffer = server->buffer;
    }
    if (func_00194038(0x80000008, reply, 0x40, 0, 0, 0) == 0)
        func_0019C310(0x800, func_00194908, reply);
}
