/* func_00182128 -- 496 bytes.
 *
 * A function of the boot executable at 0x00182128; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Joins the parts of a transfer in one buffer, then checks each page with its
 * check bytes and copies the data to the read target through the cached and
 * the uncached address. Returns 0 or the negative result of the check.
 *
 * The unit also holds func_00182258, which answers one request of the card
 * service: function 1 runs the check above, function 2 appends the received
 * bytes to the read target. It stores the result in the packet and returns it.
 * It is ported from src/boot/func_01EC52F8.c of the same project.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC51C8.c.
 */

typedef struct {
    int field_00;
    int result;         /* 0x04 */
    int page_bytes;     /* 0x08 */
    int bytes_left;     /* 0x0C */
    int part_count;     /* 0x10 */
    int part_bytes;     /* 0x14 */
} CardPageRequest;

typedef struct {
    unsigned char bytes[256];
} PagePart;

extern unsigned char D_0028C3C0[0x1000];    /* data received from the card service */
extern PagePart D_0028C3C4[];
extern unsigned char D_0028D3C0[];
extern unsigned char *D_0028E3C0;           /* the read target */
extern void *func_00184704(void *, const void *, unsigned int);
extern int func_001820A0(int bytes, unsigned char *data, const unsigned char *ecc);
extern void func_001941C0(void *start, int size);

int func_00182128(CardPageRequest *request)
{
    unsigned char *page = D_0028D3C0;
    int bytes_left;
    int size;
    int result;
    int i;

    for (i = 1; i < request->part_count; i++) {
        func_00184704(page, &D_0028C3C4[i], request->part_bytes);
        page += request->part_bytes;
    }
    page = D_0028D3C0;
    bytes_left = request->bytes_left;
    while (bytes_left > 0) {
        result = func_001820A0(request->page_bytes, page, page + request->page_bytes);
        if (result != 0)
            return result;
        size = request->page_bytes;
        if (bytes_left < size)
            size = bytes_left;
        func_00184704(D_0028E3C0, page, size);
        bytes_left -= size;
        func_00184704((void *)((unsigned int)D_0028E3C0 | 0x20000000), page, size);
        D_0028E3C0 += size;
        page += request->page_bytes + request->page_bytes / 32;
    }
    return 0;
}

void *func_00182258(int function, CardPageRequest *packet, int size)
{
    int result = 0;

    func_001941C0(D_0028C3C0, 0x1000);
    switch (function) {
    case 1:
        result = func_00182128(packet);
        break;
    case 2:
        func_00184704(D_0028E3C0, D_0028C3C0, packet->bytes_left);
        func_00184704((void *)((unsigned int)D_0028E3C0 | 0x20000000), D_0028C3C0, packet->bytes_left);
        D_0028E3C0 += packet->bytes_left;
        break;
    }
    packet->result = result;
    return packet;
}
