struct Vec3 {
    float x, y, z;
};

struct Moby {
    unsigned char reserved_00[0x10];
    struct Vec3 axis;
    unsigned char reserved_1c[0x14];
    struct Vec3 position;
};

void Lvl02Sign_GetSoundPos__FP4MobyP4VEC3(const struct Moby *sign, struct Vec3 *sound)
{
    const struct Vec3 *axis = &sign->axis;
    const struct Vec3 *position = &sign->position;

    sound->x = sign->position.x + sign->axis.x * 17.0f;
    sound->y = position->y + axis->y * 17.0f;
    sound->z = position->z + axis->z * 17.0f;
}
