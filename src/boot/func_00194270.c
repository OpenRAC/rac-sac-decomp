/* func_00194270 -- 412 bytes.
 *
 * A function of the boot executable at 0x00194270; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares the remote call library once: starts the command layer, sets up the
 * packet tables, installs the four command handlers and announces the main
 * processor to the I/O processor. The announcement is built in the second
 * entry of the request table. Then it asks for system register 0 again and
 * again until the other side has answered. A later call only turns interrupts
 * on again. The mode is not used.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifInitRpc.c.
 * That source is adapted from rac2-decomp src/core/0011CF78.c, itself from
 * rac1-decomp src/core/00119D88.c (Lombyte, MIT; see THIRD_PARTY_NOTICES.md).
 */

#define UNCACHED(address) ((void *)((unsigned int)(address) | 0x20000000))

typedef struct {
    unsigned int header[4];
    unsigned int body[12];
} SifPacket;

struct SifRpcData {
    int request_id;
    void *requests;                 /* 0x04 */
    int request_count;              /* 0x08 */
    int unk_0C;
    int unk_10;
    void *replies;                  /* 0x14 */
    int reply_count;                /* 0x18 */
    void *clients;                  /* 0x1C */
    int client_count;               /* 0x20 */
    int next_reply;                 /* 0x24 */
    void *queues;                   /* 0x28 */
};

extern int D_001D011C;
extern SifPacket D_0028FFC0[32];
extern SifPacket D_002907C0[32];
extern SifPacket D_00290FC0[32];
extern struct SifRpcData D_002917C0;

extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_00193B10(void);
extern int func_00191170(int reg);
extern int func_00191160(int reg, int value);
extern void func_00193DF8(unsigned int id, void *handler, void *data);
extern long func_00193FF8(int command, void *packet, int packet_size, int source, int destination, int size);
extern unsigned int func_00193940(int sreg);

extern void func_00194570(void *packet, void *rpc);
extern void func_00194680(void *packet, void *rpc);
extern void func_00194948(SifPacket *request, struct SifRpcData *rpc);
extern void func_00194B68(SifPacket *packet, void *rpc);

void func_00194270(int mode)
{
    SifPacket *packet;

    func_0019A4F0();
    if (D_001D011C) {
        func_0019A540();
        return;
    }
    D_001D011C = 1;
    func_0019A540();
    func_00193B10();
    func_0019A4F0();
    D_002917C0.requests = UNCACHED(D_0028FFC0);
    D_002917C0.request_count = 32;
    D_002917C0.unk_0C = 0;
    D_002917C0.unk_10 = 0;
    D_002917C0.replies = UNCACHED(D_002907C0);
    D_002917C0.reply_count = 32;
    D_002917C0.clients = UNCACHED(D_00290FC0);
    D_002917C0.client_count = 32;
    D_002917C0.next_reply = 0;
    D_002917C0.request_id = 1;
    func_00193DF8(0x80000008, func_00194570, &D_002917C0);
    func_00193DF8(0x80000009, func_00194948, &D_002917C0);
    func_00193DF8(0x8000000A, func_00194B68, &D_002917C0);
    func_00193DF8(0x8000000C, func_00194680, &D_002917C0);
    func_0019A540();
    if (func_00191170(0x80000002)) {
        return;
    }
    packet = &D_0028FFC0[1];
    packet->header[3] = 1;
    func_00193FF8(0x80000002, packet, 16, 0, 0, 0);
    while (func_00193940(0) == 0) {
    }
    func_00191160(0x80000002, 1);
}
