/* func_00160FB0 -- 64 bytes.
 *
 * A function of the boot executable at 0x00160FB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the channel at index through the last argument. Returns 0, or 37
 * without an output pointer or for an index out of range.
 */

typedef struct Channel Channel;

typedef struct Group {
    int unk_00;
    int count;           /* 0x04 */
    int unk_08;
    int field_0C;        /* 0x0C */
    int field_10;        /* 0x10 */
    Channel **channels;  /* 0x14 */
} Group;

int func_00160FB0(Group *self, int index, Channel **channel)
{
    if (!channel || index < 0 || index >= self->count) return 37;
    *channel = self->channels[index];
    return 0;
}
