struct LineParams {
    float width;
    int field_04;
    unsigned char reserved_08[4];
    float offset;
    float scale;
};

struct LineGroupFields {
    unsigned char reserved_00[8];
    float width;
    unsigned char reserved_0c[4];
    float offset;
    float scale;
    int field_18;
};

struct LineGroup {
    unsigned char reserved[0x14];
    struct LineGroupFields fields;
};

void Line_RefreshFromConfig__FP10Line_GroupP11Line_Params(
    struct LineGroup *group, const struct LineParams *params)
{
    struct LineGroupFields *fields = &group->fields;

    fields->field_18 = params->field_04;
    fields->width = params->width;
    fields->offset = params->offset;
    fields->scale = params->scale;
}
