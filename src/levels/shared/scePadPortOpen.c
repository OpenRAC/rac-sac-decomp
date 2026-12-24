/* scePadPortOpen -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens a pad port and slot. The buffer must be aligned to 64 bytes and the
 * slot must not be open yet; otherwise it can print a message and returns 0.
 * It resets the two pad packets at the start of the buffer, sends request 1
 * with port, slot and buffer to the pad server, marks the slot as open, stores
 * the buffer, the direct request of the slot and the address of its copy on
 * the server, and returns the result word. A failed call returns 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/scePadPortOpen.c.
 */

typedef struct PadPacket {
    unsigned char data[0x20];
    unsigned char unknown20[0x38];
    int frame;
    int unknown5c;
    int length;
    unsigned char unknown64[3];
    unsigned char field67;
    unsigned char unknown68[8];
    unsigned char state;
    unsigned char mode;
    unsigned char actuator_ready;
    unsigned char unknown73[0x0d];
} PadPacket;

typedef struct PadDirectRequest {
    int count;
    int kind;
    int length;
    unsigned char actuators[20];
} PadDirectRequest;

struct PadOpenData {
    int type;
    int port;
    int slot;
    int result;
    void *buffer;
    PadDirectRequest *server_request;
};

typedef struct PadSlot {
    PadPacket *packets;
    PadDirectRequest *direct_request;
    PadDirectRequest *server_request;
    unsigned int transfer;
    int open;
    int unknown14[2];
} PadSlot;

extern int D_FE_0010A84C;
extern PadSlot D_FE_00252010[2][4];
extern PadDirectRequest D_FE_00252100[2][4];
extern int D_FE_00252200;
extern int D_FE_00251FC0[];
extern void scePrintf(const char *, ...);
extern void *memset(void *, int, unsigned int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int scePadPortOpen(int port, int slot, void *buffer)
{
    PadPacket *packet;
    PadDirectRequest *request;
    struct PadOpenData *d;
    int i;

    if (((unsigned int)buffer & 0x3F) != 0) {
        if (D_FE_0010A84C)
            scePrintf("libpad: buffer addr is not 64 byte align. %08x\n", buffer);
        return 0;
    }
    if (D_FE_00252010[port][slot].open == 1) {
        if (D_FE_0010A84C)
            scePrintf("libpad: pad port is already open [%d][%d]\n", port, slot);
        return 0;
    }
    packet = (PadPacket *)buffer;
    for (i = 0; i < 2; i++) {
        packet->frame = 0;
        packet->state = 5;
        packet->mode = 2;
        packet->field67 = 0;
        memset(packet->data, 0xFF, 0x20);
        packet->length = 0;
        packet++;
    }
    d = (struct PadOpenData *)&D_FE_00252200;
    d->type = 1;
    d->port = port;
    d->slot = slot;
    d->buffer = buffer;
    if (sceSifCallRpc(D_FE_00251FC0, 1, 0, d, 0x80, d, 0x80, 0, 0) < 0)
        return 0;
    request = &D_FE_00252100[port][slot];
    D_FE_00252010[port][slot].open = 1;
    D_FE_00252010[port][slot].packets = (PadPacket *)buffer;
    D_FE_00252010[port][slot].server_request = d->server_request;
    D_FE_00252010[port][slot].direct_request = request;
    request->count = 0;
    D_FE_00252010[port][slot].transfer = 0;
    return d->result;
}
