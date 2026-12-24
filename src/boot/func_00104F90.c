/* func_00104F90 -- 80 bytes.
 *
 * A function of the boot executable at 0x00104F90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the run-time type information of the class ShipTrans. On the first
 * call it prepares the information of the base class MCPTransBase and then
 * fills in its own record with the class name and the base record.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__tf10bad_typeid.c.
 */

typedef struct {
    void *name;      /* 0x0 */
    void *vtable;    /* 0x4 */
    void *base;      /* 0x8 */
} TypeInfo;

extern TypeInfo *func_001037D8(void);
extern void func_00115968(TypeInfo *info, const char *name, TypeInfo *base);
extern TypeInfo D_002979F0;
extern TypeInfo D_00206110;
extern char D_001FB7B0[];

void *func_00104F90(void)
{
    if (D_002979F0.name == 0) {
        func_001037D8();
        func_00115968(&D_002979F0, D_001FB7B0, &D_00206110);
    }
    return &D_002979F0;
}
