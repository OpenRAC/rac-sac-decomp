/* func_00170898 -- 200 bytes.
 *
 * A function of the boot executable at 0x00170898; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates a block and copies a string of 16-bit characters into it. The
 * size asked for is the number of characters plus 2. Returns the block, or 0
 * when there is none.
 */

struct Global {
    int unk_00;
    void *pool;
};

extern struct Global *D_001B7E50;
extern const char D_00202AA0[];
extern void *func_00138058(void *pool, int size, const char *file, int line,
                           int unk_4, int unk_5);

static __inline__ int Length(const short *text)
{
    const short *end = text;

    while (*end) end++;
    return end - text;
}

static __inline__ short *Copy(short *to, const short *from)
{
    short *end = to;

    for (; (*end++ = *from++) != 0;)
        ;
    return to;
}

short *func_00170898(const short *text)
{
    short *copy = func_00138058(D_001B7E50->pool, Length(text) + 2,
                                D_00202AA0, 172, 0, 0);

    if (copy)
        Copy(copy, text);
    return copy;
}
