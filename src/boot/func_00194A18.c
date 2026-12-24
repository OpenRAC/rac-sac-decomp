/* func_00194A18 -- 476 bytes.
 *
 * A function of the boot executable at 0x00194A18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Connects a client record to a service of the I/O processor: takes a request
 * packet, fills in the client, the service and the request number and sends
 * command 0x80000009. Waits for the answer unless mode bit 0 is set. Returns
 * 0, -1 without a free packet, -2 when the send fails or -3 without a
 * semaphore.
 *
 * The second function handles a remote call to a service of the main
 * processor: it appends the server record to the waiting list of its queue,
 * copies the call data into the record and wakes an idle queue thread.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifBindRpc.c and
 * src/boot/func_01ED4520.c.
 */

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    unsigned char pad_C[0x4];
    int unk10;
    unsigned char pad_14[0x10];
    int unk24;
} SifClient;

struct SifRequest {
    unsigned int header[4];
    unsigned int flags;
    unsigned int self_address;
    int request_id;
    unsigned int client_address;
    int service;
    unsigned char payload_24[0x1c];
};
typedef struct SifRequest SifRequest;

struct SifRpcData;

extern struct SifRpcData D_002917C0;
extern char D_00205820[];
extern int func_00190D60(int *);
extern int func_00190D70(int);
extern int func_00190DA0(int);
extern SifRequest *func_00194438(struct SifRpcData *rpc);
extern void func_001944E0(SifRequest *);
extern int func_00193FF8(int, SifRequest *, int, int, int, int);

int func_00194A18(SifClient *client, int fno, int mode) {
    int sema_param[6];
    SifRequest *request;
    int sema;
    int sent;

    client->unk10 = 0;
    client->unk24 = 0;
    request = func_00194438(&D_002917C0);
    if (request == 0) {
        return -1;
    }
    client->unk4 = request->request_id;
    client->unk0 = (int)request;
    request->service = fno;
    request->self_address = (unsigned int)request;
    request->client_address = (unsigned int)client;
    if (!(mode & 1)) {
        sema_param[1] = 1;
        sema_param[2] = 0;
        sema_param[5] = (int)D_00205820;
        sema = func_00190D60(sema_param);
        client->unk8 = sema;
        if (sema < 0) {
            func_001944E0(request);
            return -3;
        }
        sent = func_00193FF8(0x80000009, request, 0x40, 0, 0, 0);
        if (sent == 0) {
            func_001944E0(request);
            func_00190D70(client->unk8);
            return -2;
        }
        func_00190DA0(client->unk8);
        func_00190D70(client->unk8);
        return 0;
    } else {
        client->unk8 = -1;
        sent = func_00193FF8(0x80000009, request, 0x40, 0, 0, 0);
        if (sent != 0) {
            return 0;
        }
        func_001944E0(request);
        return -2;
    }
}

typedef struct SifServer {
    unsigned int service_id;
    void *function;
    void *buffer;                   /* 0x08 */
    int size;                       /* 0x0C */
    unsigned int pad10[3];
    void *client;                   /* 0x1C */
    unsigned int reply_address;     /* 0x20 */
    int procedure;                  /* 0x24 */
    void *receive;                  /* 0x28 */
    int receive_size;               /* 0x2C */
    int send_command;               /* 0x30 */
    unsigned int packet_flags;      /* 0x34 */
    struct SifServer *link;         /* 0x38 */
    struct SifServer *next_request; /* 0x3C */
    struct SifQueue *queue;         /* 0x40 */
} SifServer;

typedef struct SifQueue {
    int worker_thread_id;
    int request_active;             /* 0x04 */
    SifServer *head;                /* 0x08 */
    SifServer *pending_head;        /* 0x0C */
    void *pending_tail;             /* 0x10 */
} SifQueue;

typedef struct {
    unsigned int header[4];
    unsigned int flags;             /* 0x10 */
    unsigned int self_address;      /* 0x14 */
    int request_id;                 /* 0x18 */
    void *client;                   /* 0x1C */
    union {                         /* 0x20: by command */
        struct {
            int procedure;
            int size;
            void *receive;
            int receive_size;
            int send_command;
            struct SifServer *server;
        } call;
        unsigned int words[8];
    } body;
} SifPacket;

extern int func_00191C28(int thread);

void func_00194B68(SifPacket *packet, void *rpc)
{
    SifServer *server = packet->body.call.server;
    SifQueue *queue = server->queue;

    if (queue->pending_head == 0)
        queue->pending_head = server;
    else
        ((SifServer *)queue->pending_tail)->next_request = server;
    queue->pending_tail = server;
    server->reply_address = packet->self_address;
    server->client = packet->client;
    server->procedure = packet->body.call.procedure;
    server->size = packet->body.call.size;
    server->receive = packet->body.call.receive;
    server->receive_size = packet->body.call.receive_size;
    server->send_command = packet->body.call.send_command;
    server->packet_flags = packet->flags;
    if (queue->worker_thread_id >= 0 && queue->request_active == 0)
        func_00191C28(queue->worker_thread_id);
}
