struct Vec3 {
    float x, y, z;
};

struct RibbonPoint {
    struct Vec3 position;
    struct Vec3 tangent;
    float offset;
    float width;
};

struct RibbonSample {
    unsigned char reserved[4];
    struct RibbonPoint point;
};

struct RibbonSeries {
    unsigned char reserved[8];
    int sample_address;
    unsigned short start;
    unsigned short count;
};

struct RibbonGroup {
    const struct RibbonSeries *series;
};

void RIBBON_GetCurrentPoint__FPC18RIBBON_LinearGroupP18RIBBON_LinearPoint(const struct RibbonGroup *group, struct RibbonPoint *output)
{
    const struct RibbonSeries *series = group->series;
    struct Vec3 *tangent = &output->tangent;
    int sample_offset = ((series->start + series->count) - 1) * 0x24;
    const struct RibbonSample *point = (const struct RibbonSample *)(series->sample_address + sample_offset);
    const struct Vec3 *source_tangent = &point->point.tangent;
    const struct Vec3 *source_position = &point->point.position;

    output->tangent.x = point->point.tangent.x;
    tangent->y = source_tangent->y;
    tangent->z = source_tangent->z;
    output->position.x = point->point.position.x;
    output->position.y = source_position->y;
    output->position.z = source_position->z;
    output->width = point->point.width;
    output->offset = point->point.offset;
}
