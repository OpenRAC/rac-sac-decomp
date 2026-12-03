struct DestinationVector {
    float x, y, z;
};

struct SourceVector {
    float x, y, z;
    float padding;
};

void func_001068D0(struct DestinationVector *destination, const struct SourceVector *source)
{
    destination[0].x = source[0].x;
    destination[0].y = source[0].y;
    destination[0].z = source[0].z;
    destination[1].x = source[1].x;
    destination[1].y = source[1].y;
    destination[1].z = source[1].z;
    destination[2].x = source[2].x;
    destination[2].y = source[2].y;
    destination[2].z = source[2].z;
}
