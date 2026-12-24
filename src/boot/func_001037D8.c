/* func_001037D8 -- 64 bytes.
 *
 * A function of the boot executable at 0x001037D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the run-time type information of the class MCPTransBase. On the
 * first call it fills in the record with the class name.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__tf9exception.c.
 */

struct TYPE_INFO {
    const char *name;
};

extern struct TYPE_INFO D_00206110;
extern const char D_001FB5D8[];
extern void func_00115988(void *addr, const char *name);

struct TYPE_INFO *func_001037D8(void) {
    struct TYPE_INFO *ti = &D_00206110;
    if (ti->name == 0)
        func_00115988(ti, D_001FB5D8);
    return ti;
}
