/* func_0016C460 -- 60 bytes.
 *
 * A function of the boot executable at 0x0016C460; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives a block back with func_00138FD8 to the pool at 0x108 of the object
 * D_001B8104 points to. Does nothing without such an object.
 */

typedef struct {
    char pad_000[0x108];
    char pool[0x14C];  /* 0x108 */
    int blockLength;   /* 0x254 */
} Object;

extern Object *D_001B8104;
extern const char D_00202220[];

extern void func_00138FD8(void *pool, void *block, const char *file, int line,
                          unsigned int type);

void func_0016C460(void *block)
{
    if (D_001B8104)
        func_00138FD8(D_001B8104->pool, block, D_00202220, 0, 0);
}
