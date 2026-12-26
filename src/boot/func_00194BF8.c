/* func_00194BF8 -- 512 bytes.
 *
 * Calls a function of a server on the I/O processor. Takes a packet, writes the
 * data to be sent and the reply buffer back from the cache unless the caller has
 * done so, and sends the packet. With the first bit of the mode set it returns at
 * once, else it waits here for the end of the call. A function given by the caller
 * runs at the end of the call in both cases. Returns 0, -1 without a free packet,
 * -2 when the packet cannot be sent, and -3 without a semaphore.
 *
 * Ported from OpenRAC/rac4-decomp, src/core/0012A718.c (GPL-3.0).
 */

typedef struct RpcPacket {
    char unk0[0x14];
    void *address;
    int serial;
    struct RpcClient *client;
    int function;
    int sendSize;
    int receive;
    int receiveSize;
    int replyMode;
    int server;
} RpcPacket;

typedef struct RpcClient {
    RpcPacket *packet;
    int serial;
    int semaphore;
    int unkC;
    int unk10;
    int buffer;
    int gp;
    void (*callback)(void *argument);
    void *argument;
    int server;
} RpcClient;

typedef struct SemaphoreParam {
    int currentCount;
    int maxCount;
    int initialCount;
    int waitThreads;
    unsigned int attribute;
    const char *option;
} SemaphoreParam;

extern char D_002917C0[];
extern const char D_00205830[];
extern int func_00190D60(SemaphoreParam *param);
extern int func_00190D70(int semaphore);
extern int func_00190DA0(int semaphore);
extern int func_00193FF8(unsigned int command, void *packet, int packetSize, void *source, int destination, int size);
extern void func_001941C0(void *address, int size);
extern RpcPacket *func_00194438(void *pool);
extern void func_001944E0(void *packet);

/* Reads the global pointer, which C cannot name. */
static __inline__ void *EeGetGp(void)
{
    void *r;

    __asm__ __volatile__("move %0,$28" : "=r"(r));
    return r;
}

int func_00194BF8(RpcClient *client, int function, int mode, void *send, int sendSize, void *receive,
                  int receiveSize, void (*callback)(void *), void *argument)
{
    RpcPacket *packet;
    SemaphoreParam param;

    packet = func_00194438(D_002917C0);
    if (packet == 0) return -1;
    client->argument = argument;
    client->serial = packet->serial;
    client->packet = packet;
    client->callback = callback;
    client->gp = (int)EeGetGp();
    packet->function = function;
    packet->sendSize = sendSize;
    packet->receive = (int)receive;
    packet->receiveSize = receiveSize;
    packet->address = packet;
    packet->client = client;
    packet->server = client->server;
    if (!(mode & 2)) {
        if (send == receive) {
            func_001941C0(send, sendSize < receiveSize ? receiveSize : sendSize);
        } else {
            if (sendSize > 0) func_001941C0(send, sendSize);
            if (receiveSize > 0) func_001941C0(receive, receiveSize);
        }
    }
    if (mode & 1) {
        if (callback == 0) {
            packet->replyMode = 0;
        } else {
            packet->replyMode = 1;
        }
        client->semaphore = -1;
        if (func_00193FF8(0x8000000A, packet, 0x40, send, client->buffer, sendSize) != 0) return 0;
        func_001944E0(packet);
        return -2;
    }
    param.initialCount = 0;
    param.maxCount = 1;
    param.option = D_00205830;
    client->semaphore = func_00190D60(&param);
    if (client->semaphore < 0) {
        func_001944E0(packet);
        return -3;
    }
    packet->replyMode = 1;
    if (func_00193FF8(0x8000000A, packet, 0x40, send, client->buffer, sendSize) == 0) {
        func_00190D70(client->semaphore);
        func_001944E0(packet);
        return -2;
    }
    func_00190DA0(client->semaphore);
    func_00190D70(client->semaphore);
    return 0;
}
