/* Release__21AglSimplePtlContainer -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the container through its virtual destructor when the pointer is not null.
 */

struct VtblEntry {
    short delta;                /* 0x0 */
    short index;                /* 0x2 */
    void (*func)(void *, int);  /* 0x4 */
};

struct AglSimplePtlContainer {
    char pad_00[0x54];
    struct VtblEntry *vtbl;     /* 0x54 */
};

void Release__21AglSimplePtlContainer(struct AglSimplePtlContainer *self)
{
    if (self != 0) {
        struct VtblEntry *vtbl = self->vtbl;
        char *base = (char *)self + 0x10;
        vtbl[1].func(base + vtbl[1].delta, 3);
    }
}
