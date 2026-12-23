/* func_FE_0D2E88 -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the spare bytes of the pages just read, checks each page against its
 * ECC and copies it to the caller's buffer. The second function is the server
 * routine that receives the data of a fast memory card read.
 */

typedef struct {
    int field_00;                       /* 0x00 */
    int result;                         /* 0x04 */
    int page_size;                      /* 0x08 */
    int size;                           /* 0x0C */
    int count;                          /* 0x10 */
    int spare_size;                     /* 0x14 */
} McFastPacket;

extern unsigned char D_FE_002539C0[];   /* receive buffer */
extern unsigned char D_FE_002549C0[];   /* page and ECC data */
extern unsigned char *D_FE_002559C0;    /* where the caller wants the data */

extern void *memcpy(void *, const void *, unsigned int);
extern void sceSifWriteBackDCache(void *, int);
extern int func_FE_0D2E00(int bytes, unsigned char *data, const unsigned char *ecc);

int func_FE_0D2E88(McFastPacket *packet)
{
    unsigned char *data;
    int rest;
    int size;
    int result;
    int i;

    data = D_FE_002549C0;
    for (i = 1; i < packet->count; i++) {
        memcpy(data, &D_FE_002539C0[i * 256 + 4], packet->spare_size);
        data += packet->spare_size;
    }
    data = D_FE_002549C0;
    for (rest = packet->size; rest > 0; rest -= size) {
        result = func_FE_0D2E00(packet->page_size, data, data + packet->page_size);
        if (result != 0) {
            return result;
        }
        size = packet->page_size;
        if (rest < size) {
            size = rest;
        }
        memcpy(D_FE_002559C0, data, size);
        memcpy((void *)((unsigned int)D_FE_002559C0 | 0x20000000), data, size);
        D_FE_002559C0 += size;
        data += packet->page_size + packet->page_size / 32;
    }
    return 0;
}

void *func_FE_0D2FB8(int command, McFastPacket *packet)
{
    int result = 0;

    sceSifWriteBackDCache(D_FE_002539C0, 0x1000);
    switch (command) {
    case 1:
        result = func_FE_0D2E88(packet);
        break;
    case 2:
        memcpy(D_FE_002559C0, D_FE_002539C0, packet->size);
        memcpy((void *)((unsigned int)D_FE_002559C0 | 0x20000000), D_FE_002539C0, packet->size);
        D_FE_002559C0 += packet->size;
        break;
    }
    packet->result = result;
    return packet;
}
