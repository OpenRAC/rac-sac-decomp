struct DestinationVector {
    float x, y, z;
};

struct SourceVector {
    float x, y, z;
};

void func_00106970(struct DestinationVector *destination, const struct SourceVector *source)
{
    struct DestinationVector *destination_1;
    const struct SourceVector *source_1;
    struct DestinationVector *destination_2;
    const struct SourceVector *source_2;

    source_1 = &source[1];
    destination_1 = &destination[1];
    source_2 = &source[2];
    destination[0].x = source[0].x;
    destination_2 = &destination[2];
    destination[0].y = source[0].y;
    destination[0].z = source[0].z;
    destination[1].x = source[1].x;
    destination_1->y = source_1->y;
    destination_1->z = source_1->z;
    destination[2].x = source[2].x;
    destination_2->y = source_2->y;
    destination_2->z = source_2->z;
}
