struct ShrapnelModel {
    unsigned char reserved[4];
    unsigned int ready;
};

struct ShrapnelType {
    unsigned char reserved_00[4];
    unsigned int enabled;
    unsigned char reserved_08[0x10];
    const struct ShrapnelModel *model;
    unsigned char reserved_1c[0x18];
};

struct MobyClass {
    unsigned char reserved[4];
    const struct ShrapnelType *types;
};

struct Moby {
    unsigned char reserved[0x40];
    const struct MobyClass *kind;
    unsigned char index;
};

int GooShrapnel_Init__FP4Moby(struct Moby *moby)
{
    const struct ShrapnelType *type = &moby->kind->types[moby->index];
    const struct ShrapnelModel *model;

    if (type == 0 || type->enabled == 0 || (model = type->model) == 0 || model->ready == 0)
        return 0;
    return 1;
}
