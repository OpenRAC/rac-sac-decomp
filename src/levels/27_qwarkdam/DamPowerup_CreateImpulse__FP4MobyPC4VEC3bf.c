struct Vec3 {
    float x, y, z;
};

struct ImpulseData {
    unsigned char reserved_00[0xD0];
    struct Vec3 direction;
    unsigned char reserved_dc[0x20];
    float magnitude;
    unsigned char reserved_100[4];
    unsigned char mode;
};

struct Moby {
    unsigned char reserved[0x58];
    struct ImpulseData *data;
};

void DamPowerup_CreateImpulse__FP4MobyPC4VEC3bf(
    struct Moby *moby, const struct Vec3 *direction, int mode, float scale)
{
    struct ImpulseData *data = moby->data;
    struct Vec3 *impulse = &data->direction;

    data->magnitude = scale * 20.0f;
    data->direction.x = direction->x;
    impulse->y = direction->y;
    impulse->z = direction->z;
    data->mode = mode;
}
