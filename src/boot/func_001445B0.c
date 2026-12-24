/* func_001445B0 -- 112 bytes.
 *
 * A function of the boot executable at 0x001445B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the position and the velocity of a channel. Each result is
 * optional. Returns 36 for a channel without a voice, 48 when mode bit 0x10 of
 * the first voice is not set, otherwise 0.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;
typedef struct Real {
    char pad_00[0x1C];
    unsigned int mode;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0xD4];
    VEC3 position;
    VEC3 velocity;
} Channel;

int func_001445B0(Channel *self, VEC3 *first, VEC3 *second)
{
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->mode & 0x10)) return 48;
    if (first) {
        first->x = self->position.x;
        first->y = self->position.y;
        first->z = self->position.z;
    }
    if (second) {
        second->x = self->velocity.x;
        second->y = self->velocity.y;
        second->z = self->velocity.z;
    }
    return 0;
}
