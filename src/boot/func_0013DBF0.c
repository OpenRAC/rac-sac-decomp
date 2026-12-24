/* func_0013DBF0 -- 72 bytes.
 *
 * A function of the boot executable at 0x0013DBF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the volume of a group, limited to the range from 0 to 1, and brings the
 * effective volumes up to date.
 */

typedef struct Group {
    char pad_00[0x3C];
    float volume;
} Group;
extern int func_0013D288(Group *self);

int func_0013DBF0(Group *self, float volume)
{
    if (volume < 0.0f) volume = 0.0f;
    if (volume > 1.0f) volume = 1.0f;
    self->volume = volume;
    return func_0013D288(self);
}
