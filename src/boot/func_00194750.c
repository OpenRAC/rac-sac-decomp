/* func_00194750 -- 356 bytes.
 *
 * A function of the boot executable at 0x00194750; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks the I/O processor to copy a block of its memory to the main memory.
 * Takes a request packet, fills in the source, the destination and the size
 * and sends command 0x8000000C. Waits for the answer unless mode bit 0 is
 * set. Returns 0, -1 without a free packet, -2 when the send fails or -3
 * without a semaphore.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifBindRpc.c.
 */

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} SifClient;

struct SifRequest {
    unsigned int header[4];
    unsigned int flags;
    unsigned int self_address;
    int request_id;
    unsigned int client_address;
    int source;                     /* 0x20 */
    int destination;                /* 0x24 */
    int size;                       /* 0x28 */
    unsigned char payload_2C[0x14];
};
typedef struct SifRequest SifRequest;

struct SifRpcData;

extern struct SifRpcData D_002917C0;
extern char D_00205810[];
extern int func_00190D60(int *);
extern int func_00190D70(int);
extern int func_00190DA0(int);
extern SifRequest *func_00194438(struct SifRpcData *rpc);
extern void func_001944E0(SifRequest *);
extern int func_00193FF8(int, SifRequest *, int, int, int, int);

int func_00194750(SifClient *client, int source, int destination, int size, int mode) {
    int sema_param[6];
    SifRequest *request;
    int sema;
    int sent;

    request = func_00194438(&D_002917C0);
    if (request == 0) {
        return -1;
    }
    client->unk4 = request->request_id;
    client->unk0 = (int)request;
    request->source = source;
    request->destination = destination;
    request->size = size;
    request->self_address = (unsigned int)request;
    request->client_address = (unsigned int)client;
    if (!(mode & 1)) {
        sema_param[1] = 1;
        sema_param[2] = 0;
        sema_param[5] = (int)D_00205810;
        sema = func_00190D60(sema_param);
        client->unk8 = sema;
        if (sema < 0) {
            func_001944E0(request);
            return -3;
        }
        sent = func_00193FF8(0x8000000C, request, 0x40, 0, 0, 0);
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
        sent = func_00193FF8(0x8000000C, request, 0x40, 0, 0, 0);
        if (sent != 0) {
            return 0;
        }
        func_001944E0(request);
        return -2;
    }
}
