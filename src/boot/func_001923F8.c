/* func_001923F8 -- 208 bytes.
 *
 * A function of the boot executable at 0x001923F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads characters from the receive ring of the debug terminal, waiting for
 * each one, until the buffer is full or a line feed or carriage return is
 * stored. Returns the number of characters read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceTtyRead.c.
 */

typedef struct {
    int f0;
    volatile int f4;
    unsigned char *f8;
} Type1;
typedef struct {
    unsigned char pad0[0x18];
    Type1 *f18;
} Type2;
extern Type2 D_0028F990;
extern void func_001920A8();

int func_001923F8(char *buf, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        while (D_0028F990.f18->f4 == 0) {
        }
        buf[i] = *D_0028F990.f18->f8;
        func_001920A8(D_0028F990.f18);
        if (buf[i] == '\n' || buf[i] == '\r') {
            return i + 1;
        }
    }
    return i;
}
