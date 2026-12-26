/* func_00194570 -- 204 bytes.
 *
 * Handles the end of a remote call. For a call to a server, runs the function of
 * the caller with the global pointer that was saved for it; for a request to find
 * a server, stores the server and its buffer. Then wakes the thread that waits
 * and gives the packet back. Two other commands need nothing more: their empty
 * cases stand for a test for a higher command number in the retail code, whose
 * result changes nothing. The retail code also reads the global pointer once more
 * after the callback, without using it.
 *
 * Ported from OpenRAC/rac4-decomp, src/core/0012A090.c (GPL-3.0).
 */

typedef struct RpcClient {
    void *packet;
    int serial;
    int semaphore;
    int unkC;
    int unk10;
    void *buffer;
    void *gp;
    void (*callback)(void *argument);
    void *argument;
    void *server;
} RpcClient;

typedef struct RpcReply {
    char unk0[0x1C];
    RpcClient *client;
    unsigned int command;
    void *server;
    void *buffer;
} RpcReply;

extern int func_00190D90(int semaphore);
extern void func_001944E0(void *packet);

/* Reads the global pointer, which C cannot name. */
static __inline__ void *EeGetGp(void)
{
    void *r;

    __asm__ __volatile__("move %0,$28" : "=r"(r));
    return r;
}

/* Sets the global pointer, which C cannot name. */
static __inline__ void EeSetGp(void *p)
{
    __asm__ __volatile__("move $28,%0" : : "r"(p) : "memory");
}

void func_00194570(RpcReply *reply)
{
    RpcClient *client;

    switch (reply->command) {
    case 0x8000000A:
        client = reply->client;
        if (client->callback) {
            void *gp = client->gp;
            void *savedGp = EeGetGp();

            EeSetGp(gp);
            client->callback(client->argument);
            EeGetGp();
            EeSetGp(savedGp);
        }
        break;
    case 0x80000009:
        reply->client->server = reply->server;
        reply->client->buffer = reply->buffer;
        break;
    case 0x8000000B:
    case 0x8000000C:
        break;
    }
    client = reply->client;
    if (client->semaphore >= 0) func_00190D90(client->semaphore);
    func_001944E0(client->packet);
    client->packet = 0;
}
