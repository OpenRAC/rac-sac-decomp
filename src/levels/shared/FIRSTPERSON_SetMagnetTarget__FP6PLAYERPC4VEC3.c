struct Vec3 {
    float x, y, z;
};

struct Player {
    unsigned char reserved_00[0x6AC];
    unsigned int camera_flags;
    unsigned char reserved_6b0[0xA0];
    struct Vec3 magnet_target;
};

void FIRSTPERSON_SetMagnetTarget__FP6PLAYERPC4VEC3(struct Player *player, const struct Vec3 *target)
{
    struct Vec3 *destination = &player->magnet_target;

    player->camera_flags |= 8;
    player->magnet_target.x = target->x;
    destination->y = target->y;
    destination->z = target->z;
}
