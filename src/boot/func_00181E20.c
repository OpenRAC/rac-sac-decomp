/* func_00181E20 -- 104 bytes.
 *
 * A function of the boot executable at 0x00181E20; its placement is
 * listed in config/boot/bodies.tsv.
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

extern SifQueue D_0028C2C0;
extern SifServer D_0028C2D8;
extern unsigned char D_0028C340[];
extern int func_00190C50(void);
extern void func_00194E38(SifQueue *queue, int rpc);
extern void func_00194ED0(SifServer *server, unsigned int service_id,
                              SifRpcFunction function, void *buffer,
                              unsigned int auxiliary_word_10,
                              unsigned int auxiliary_word_14, SifQueue *queue);
extern void func_001952E8(SifQueue *queue);
extern void *func_00182258(int procedure, void *buffer, int size);

void func_00181E20(void *argument)
{
    func_00194E38(&D_0028C2C0, func_00190C50());
    func_00194ED0(&D_0028C2D8, 0x80000400, func_00182258, D_0028C340, 0, 0,
                      &D_0028C2C0);
    func_001952E8(&D_0028C2C0);
}
