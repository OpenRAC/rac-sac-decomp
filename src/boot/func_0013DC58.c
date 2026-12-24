/* func_0013DC58 -- 48 bytes.
 *
 * A function of the boot executable at 0x0013DC58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the pitch of a group, at least 0, and brings the effective pitches up
 * to date.
 */

typedef struct Group {
    char pad_00[0x54];
    float pitch;
} Group;
extern int func_0013DC88(Group *self);

int func_0013DC58(Group *self, float pitch)
{
    if (pitch < 0.0f) pitch = 0.0f;
    self->pitch = pitch;
    return func_0013DC88(self);
}
