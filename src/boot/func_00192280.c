/* func_00192280 -- 372 bytes.
 *
 * A function of the boot executable at 0x00192280; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends up to 256 characters to the debug terminal, with a carriage return in
 * front of every line feed, and waits until the packet is sent. Interrupts are
 * disabled meanwhile. Returns the number of characters taken from the buffer,
 * or -1 when a packet is still being sent or the request fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceTtyWrite.c.
 */

typedef struct {
    int sock;
    int len;
    int pad8;
    int busy;
    signed char *pkt;
} St_TTY;

extern volatile St_TTY D_0028F990;
extern unsigned char D_0028F9C0[];
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern int sceDeci2ReqSend(int, signed char);
extern void func_0019C820(int);

int func_00192280(signed char *buf, int len)
{
    int count = 0;
    int i = 0;
    int r;
    signed char *pkt;
    signed char *dst;

    if (D_0028F990.busy != 0) {
        return -1;
    }
    r = func_0019A4F0();
    pkt = (signed char *)((unsigned int)D_0028F9C0 | 0x20000000);
    D_0028F990.busy = 1;
    D_0028F990.pkt = pkt;
    dst = pkt + 0xC;
    while (--len != -1) {
        if (*buf == '\n') {
            *dst++ = '\r';
            if (++i >= 0x100) {
                break;
            }
        }
        *dst++ = *buf++;
        count++;
        if (++i >= 0x100) {
            break;
        }
    }
    D_0028F990.len = i + 0xC;
    *(unsigned short *)pkt = D_0028F990.len;
    if (sceDeci2ReqSend(D_0028F990.sock, pkt[7]) < 0) {
        D_0028F990.busy = 0;
        if (r != 0) {
            func_0019A540();
        }
        return -1;
    }
    while (D_0028F990.busy != 0) {
        func_0019C820(D_0028F990.sock);
    }
    if (r != 0) {
        func_0019A540();
    }
    return count;
}
