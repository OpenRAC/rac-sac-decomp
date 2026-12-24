/* func_001389E8 -- 68 bytes.
 *
 * A function of the boot executable at 0x001389E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Changes the size of memory of the global pool with func_00138438. The last
 * argument of that call is 0.
 */

typedef struct Pool Pool;

typedef struct Globals {
    int unk_00;
    Pool *pool;    /* 0x04 */
} Globals;

extern Globals *D_001B7E50;

extern void *func_00138438(Pool *pool, void *p, int size, const char *file, int line, unsigned int type);

void *func_001389E8(void *p, int size, const char *file, int line)
{
    return func_00138438(D_001B7E50->pool, p, size, file, line, 0);
}
