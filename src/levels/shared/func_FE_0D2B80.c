/* func_FE_0D2B80 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Thread that serves requests of the I/O processor for the memory card library:
 * sets up a request queue for itself, registers the server 0x80000400 and enters
 * the request loop. It does not return.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC4EC0.c.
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

extern SifQueue D_FE_002538C0;
extern SifServer D_FE_002538D8;
extern unsigned char D_FE_00253940[];
extern int GetThreadId(void);
extern void sceSifSetRpcQueue(SifQueue *queue, int rpc);
extern void sceSifRegisterRpc(SifServer *server, unsigned int service_id,
                              SifRpcFunction function, void *buffer,
                              unsigned int auxiliary_word_10,
                              unsigned int auxiliary_word_14, SifQueue *queue);
extern void sceSifRpcLoop(SifQueue *queue);
extern void *func_FE_0D2FB8(int procedure, void *buffer, int size);

void func_FE_0D2B80(void *argument)
{
    sceSifSetRpcQueue(&D_FE_002538C0, GetThreadId());
    sceSifRegisterRpc(&D_FE_002538D8, 0x80000400, func_FE_0D2FB8, D_FE_00253940, 0, 0,
                      &D_FE_002538C0);
    sceSifRpcLoop(&D_FE_002538C0);
}
