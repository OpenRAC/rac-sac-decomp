/* Builtin type metadata layout, as used by the GCC RTTI accessors. */

struct TypeInfo {
    const char *name;
    const void *vtable;
};

extern struct TypeInfo D_001B2858;
extern const char D_001FBC08[];
extern unsigned char D_001FBC98[];

struct TypeInfo *func_00118F48(void)
{
    struct TypeInfo *info;

    if (D_001B2858.name == 0) {
        info = &D_001B2858;
        if (info != 0) {
            info->name = D_001FBC08;
            info->vtable = D_001FBC98;
        }
    }
    return &D_001B2858;
}
