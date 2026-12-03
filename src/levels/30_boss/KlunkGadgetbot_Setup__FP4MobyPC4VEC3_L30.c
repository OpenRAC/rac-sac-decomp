struct Vec3 {
    float x, y, z;
};

struct GadgetBotData {
    unsigned char reserved[0x18];
    struct Vec3 position;
};

struct Moby {
    unsigned char reserved[0x58];
    struct GadgetBotData *data;
};

void KlunkGadgetbot_Setup__FP4MobyPC4VEC3(struct Moby *moby, const struct Vec3 *position)
{
    struct GadgetBotData *data = moby->data;
    struct Vec3 *destination = &data->position;

    data->position.x = position->x;
    destination->y = position->y;
    destination->z = position->z;
    data->position.y += 1.0f;
}
