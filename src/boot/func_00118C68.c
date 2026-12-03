struct AttributeTypeInfo {
    const char *name;
    const void *vtable;
    const char *base;
    const char *attributes;
};

extern unsigned char D_001FBCA8[];

void func_00118C68(struct AttributeTypeInfo *info, const char *name, const char *attributes, const char *base)
{
    if (info != 0) {
        info->name = name;
        info->vtable = D_001FBCA8;
        info->base = base;
        info->attributes = attributes;
    }
}
