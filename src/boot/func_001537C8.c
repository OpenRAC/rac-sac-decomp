/* func_001537C8 -- 192 bytes.
 *
 * A function of the boot executable at 0x001537C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies a string into a new block of memory from func_00138058 and returns the
 * copy, or 0 when there is no block.
 */

typedef struct Globals {
    int unk_00;
    void *pool;
} Globals;
extern Globals *D_001B7E50;
extern const char D_00201570[];
extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);

static __inline__ int Length(const char *text)
{
    const char *end = text;
    while (*end) end++;
    return end - text;
}

static __inline__ char *Copy(char *to, const char *from)
{
    char *end;
    for (end = to; (*end++ = *from++) != 0;) ;
    return to;
}

char *func_001537C8(const char *text)
{
    char *copy = func_00138058(D_001B7E50->pool, Length(text) + 1, D_00201570, 225, 0, 0);
    if (copy) Copy(copy, text);
    return copy;
}
