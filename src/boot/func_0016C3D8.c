/* func_0016C3D8 -- 76 bytes.
 *
 * A function of the boot executable at 0x0016C3D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates a block of the given size with func_00138058 from the pool at 0x108
 * of the object D_001B8104 points to. Returns 0 without such an object.
 */

typedef struct {
    char pad_000[0x108];
    char pool[0x14C];  /* 0x108 */
    int blockLength;   /* 0x254 */
} Object;

extern Object *D_001B8104;
extern const char D_00202330[];

extern void *func_00138058(void *pool, int size, const char *file, int line,
                           unsigned int type, int clear);

void *func_0016C3D8(int size)
{
    if (!D_001B8104)
        return 0;
    return func_00138058(D_001B8104->pool, size, D_00202330, 1836, 0, 0);
}
