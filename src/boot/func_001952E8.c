/* func_001952E8 -- 64 bytes.
 *
 * A function of the boot executable at 0x001952E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Serves one remote-call queue for ever. It runs every pending request in
 * order and puts the calling thread to sleep when the queue is empty.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifRpcLoop.c.
 */

typedef struct SifServer SifServer;
typedef struct SifQueue SifQueue;

extern SifServer *sceSifGetNextRequest(SifQueue *queue);
extern void func_00195120(SifServer *server);
extern int func_00190C80(void);

void func_001952E8(SifQueue *queue)
{
    SifServer *server;

    for (;;) {
        while ((server = sceSifGetNextRequest(queue)) != 0)
            func_00195120(server);
        func_00190C80();
    }
}
