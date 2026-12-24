/* func_001447C0 -- 80 bytes.
 *
 * A function of the boot executable at 0x001447C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the vector at 0x17C of a channel; the result is optional. Returns 36
 * for a channel without a voice, 48 when mode bit 0x10 of the first voice is not
 * set, otherwise 0.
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
    char pad_74[0x108];
    VEC3 unk_17C;
} Channel;

int func_001447C0(Channel *self, VEC3 *out)
{
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->mode & 0x10)) return 48;
    if (out) *out = self->unk_17C;
    return 0;
}
