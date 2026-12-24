/* func_00144E98 -- 208 bytes.
 *
 * A function of the boot executable at 0x00144E98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Computes the volume at which a channel is heard: 0 when bit 0x2 of its
 * flags is set, otherwise the product of its own volume and that of its
 * group, with the further factors of a voice that has flag 0x10. The factor
 * at offset 0xA0 is included on request. Returns 37 without a place for the
 * result, 36 when the channel has no voice, otherwise 0. The multiplication by
 * the second factor of the group stands in both branches, as in the retail code.
 */

typedef struct Real {
    char pad_00[0x1C];
    unsigned int flags;
} Real;
typedef struct Group {
    char pad_00[0x40];
    float unk_40;
    char pad_44[0x8];
    float unk_4C;
} Group;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x4];
    unsigned int flags;
    char pad_7C[0x14];
    Group *group;
    char pad_94[0xC];
    float unk_A0;
    char pad_A4[0x28];
    float volume;
    char pad_D0[0x6C];
    float unk_13C;
    float unk_140;
    char pad_144[0x28];
    float unk_16C;
    char pad_170[0x18];
    float unk_188;
    char pad_18C[0xC];
    float unk_198;
} Channel;

int func_00144E98(Channel *self, float *volume, int useA0)
{
    if (!volume) return 37;
    if (!self->reals[0]) return 36;
    if (self->flags & 2) {
        *volume = 0.0f;
        return 0;
    }
    if (self->reals[0]->flags & 0x10) {
        float level = self->volume * self->unk_140 * self->unk_16C * (1.0f - self->unk_188) * (1.0f - self->unk_198);
        float a = self->unk_13C;
        float b = self->group->unk_4C;
        float c = self->group->unk_40;
        float result;
        if (useA0) result = level * self->unk_A0 * b;
        else result = level * b;
        *volume = result * a * c;
    } else {
        float level = self->volume * self->group->unk_40;
        if (useA0) level *= self->unk_A0;
        *volume = level;
    }
    return 0;
}
