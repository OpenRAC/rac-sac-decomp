/* func_0011DB88 -- 48 bytes.
 *
 * A function of the boot executable at 0x0011DB88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the optional function at 0x18 of a movie's file reader with the reader
 * and returns its result, or -1 when the reader has no such function.
 */

typedef struct BinkIo BinkIo;

struct BinkIo {
    unsigned char fields00[0x18];
    int (*callback_18)(BinkIo *io);
};

typedef struct {
    unsigned char fields00[0xf0];
    BinkIo io;
} Bink;

int func_0011DB88(Bink *bink)
{
    if (bink->io.callback_18 == 0)
        return -1;
    return bink->io.callback_18(&bink->io);
}
