struct TypeInfo {
    const char *name;
    const void *vtable;
};

extern unsigned char D_001FBC78[];

void func_00118CB0(struct TypeInfo *info, const char *name, const void *type)
{
    if (info != 0) {
        info->name = name;
        info->vtable = D_001FBC78;
    }
}
