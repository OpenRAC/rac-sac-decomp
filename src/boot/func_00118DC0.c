/* Builtin type metadata layout, as used by the GCC RTTI accessors. */

struct TypeInfo {
    const char *name;
    const void *vtable;
};

extern struct TypeInfo D_001B2820;
extern const char D_001FBBD0[];
extern unsigned char D_001FBC98[];

struct TypeInfo *func_00118DC0(void)
{
    struct TypeInfo *info;

    if (D_001B2820.name == 0) {
        info = &D_001B2820;
        if (info != 0) {
            info->name = D_001FBBD0;
            info->vtable = D_001FBC98;
        }
    }
    return &D_001B2820;
}
