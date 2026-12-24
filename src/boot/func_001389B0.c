/* func_001389B0 -- 56 bytes.
 *
 * A function of the boot executable at 0x001389B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its arguments on to func_00139130 for the global pool, with 0 as the
 * last argument.
 */

typedef struct Pool Pool;

typedef struct Globals {
    int unk_00;
    Pool *pool;    /* 0x04 */
} Globals;

extern Globals *D_001B7E50;

extern void *func_00139130(Pool *pool, int size, const char *file, int line, unsigned int type);

void *func_001389B0(int size, const char *file, int line)
{
    return func_00139130(D_001B7E50->pool, size, file, line, 0);
}
