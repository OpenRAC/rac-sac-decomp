/* func_00144758 -- 100 bytes.
 *
 * A function of the boot executable at 0x00144758; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the vector at 0x17C of a channel and its flag 0x10. Returns 36 for a
 * channel without a voice, 48 when mode bit 0x10 of the first voice is not set,
 * 37 without a vector, otherwise 0.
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
    char pad_74[0x4];
    unsigned int flags;
    char pad_7C[0x100];
    VEC3 unk_17C;
} Channel;

int func_00144758(Channel *self, VEC3 *value)
{
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->mode & 0x10)) return 48;
    if (!value) return 37;
    self->unk_17C = *value;
    self->flags |= 0x10;
    return 0;
}
