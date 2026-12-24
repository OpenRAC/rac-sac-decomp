/* func_00160FF0 -- 92 bytes.
 *
 * A function of the boot executable at 0x00160FF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports the memory of a group to func_001494C8 under the number 5: the 24
 * bytes of the group and, when present, its array of channel pointers.
 * Returns 0.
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

extern void func_001494C8(void *tracker, int kind, int size);

int func_00160FF0(Group *self, void *tracker)
{
    func_001494C8(tracker, 5, sizeof(Group));
    if (self->channels) func_001494C8(tracker, 5, self->count * sizeof(Channel *));
    return 0;
}
