/* func_0013DD60 -- 164 bytes.
 *
 * A function of the boot executable at 0x0013DD60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets two levels of a group, each limited to the range from 0 to 1, and
 * brings the effective levels up to date.
 */

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

typedef struct Group {
    char pad_00[0x44];
    float unk_44;
    float unk_48;
} Group;
extern int func_0013D360(Group *self);

int func_0013DD60(Group *self, float a, float b)
{
    a = MAX(MIN(a, 1.0f), 0.0f);
    b = MAX(MIN(b, 1.0f), 0.0f);
    self->unk_44 = a;
    self->unk_48 = b;
    return func_0013D360(self);
}
