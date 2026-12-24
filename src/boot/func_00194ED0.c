/* func_00194ED0 -- 208 bytes.
 *
 * A function of the boot executable at 0x00194ED0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Registers a remote call server: fills the record with the service number,
 * the handler and the buffers and appends it to the end of the list of its
 * queue, with interrupts disabled.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifRegisterRpc.c.
 */

typedef struct SifServer SifServer;
typedef struct SifQueue SifQueue;
typedef void *(*SifRpcFunction)(int procedure, void *buffer, int size);

struct SifServer {
    unsigned int service_id;
    SifRpcFunction function;
    void *buffer;
    unsigned char unknown_0c[4];
    unsigned int auxiliary_word_10;
    unsigned int auxiliary_word_14;
    unsigned char unknown_18[0x20];
    SifServer *link;
    SifServer *next_request;
    SifQueue *queue;
};

struct SifQueue {
    int worker_thread_id;
    int request_active;
    SifServer *head;
    SifServer *pending_head;
    SifServer *pending_tail;
    SifQueue *link;
};

typedef struct {
    int pid;
    void *pkt_table;
    int pkt_table_len;
    int unk0C;
    int unk10;
    void *rdata_table;
    int rdata_table_len;
    void *client_table;
    int client_table_len;
    int rdata_table_idx;
    SifQueue *queue_head;
} SifRpcData;

extern int func_0019A4F0(void);
extern int func_0019A540(void);

void func_00194ED0(SifServer *server, unsigned int service_id,
                       SifRpcFunction function, void *buffer,
                       unsigned int auxiliary_word_10,
                       unsigned int auxiliary_word_14, SifQueue *queue)
{
    SifServer *head;

    func_0019A4F0();
    server->next_request = 0;
    server->link = 0;
    server->service_id = service_id;
    head = queue->head;
    server->function = function;
    server->buffer = buffer;
    server->auxiliary_word_10 = auxiliary_word_10;
    server->auxiliary_word_14 = auxiliary_word_14;
    server->queue = queue;

    if (head == 0) {
        queue->head = server;
    } else {
        SifServer *entry = head;

        while (entry->link != 0)
            entry = entry->link;
        entry->link = server;
    }

    func_0019A540();
}
