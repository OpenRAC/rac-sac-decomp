/* Builtin type metadata layout, as used by the GCC RTTI accessors. */

struct TypeInfo {
    const char *name;
    const void *vtable;
};

extern struct TypeInfo D_001B2848;
extern const char D_001FBBF8[];
extern unsigned char D_001FBC98[];

struct TypeInfo *func_00118ED8(void)
{
    struct TypeInfo *info;

    if (D_001B2848.name == 0) {
        info = &D_001B2848;
        if (info != 0) {
            info->name = D_001FBBF8;
            info->vtable = D_001FBC98;
        }
    }
    return &D_001B2848;
}
