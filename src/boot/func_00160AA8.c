/* func_00160AA8 -- 692 bytes.
 *
 * A function of the boot executable at 0x00160AA8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates channels of a group. With index -1 it collects count channels that
 * are neither in use nor playing; channels with flag 0x1000 are taken only when
 * the last argument is set. Otherwise it takes the one channel at index. The
 * channels go to out; a search also stores the number found in foundCount when
 * that is given. Channels collected by an incomplete search are marked free
 * again. Returns 0, 37 without an output array, or 10 when the request cannot be
 * met. The original code stores the flags once for every flag it changes.
 */

typedef struct Method {
    short offset;    /* 0x00 */
    short index;     /* 0x02 */
    int (*call)();   /* 0x04 */
} Method;

typedef struct Channel {
    char pad_00[0x20];
    unsigned int flags;  /* 0x20 */
    char pad_24[0x28];
    Method *methods;     /* 0x4C */
} Channel;

typedef struct Group {
    int unk_00;
    int count;           /* 0x04 */
    int unk_08;
    int field_0C;        /* 0x0C */
    int field_10;        /* 0x10 */
    Channel **channels;  /* 0x14 */
} Group;

int func_00160AA8(Group *self, Channel **out, int index, int count, int *foundCount, int all)
{
    int found = 0;
    int i;

    if (!out) {
        if (foundCount) *foundCount = 0;
        return 37;
    }
    if (index == -1) {
        for (i = 0; i < self->count; i++) {
            Channel *channel = self->channels[i];
            int playing;

            if (channel->flags & 0x110) continue;
            if ((channel->flags & 0x1000) && !all) continue;
            if (channel->methods[32].call((char *)channel + channel->methods[32].offset, &playing, 1)) continue;
            if (playing) continue;
            self->channels[i]->flags |= 0x10;
            self->channels[i]->flags |= 0x100;
            self->channels[i]->flags &= ~0x80;
            self->channels[i]->flags &= ~0x1000;
            out[found] = self->channels[i];
            found++;
            if (found == count) {
                if (foundCount) *foundCount = found;
                return 0;
            }
        }
    } else if (index >= 0 && index < self->count) {
        if (count > 1) return 10;
        self->channels[index]->flags |= 0x10;
        self->channels[index]->flags |= 0x100;
        self->channels[index]->flags &= ~0x80;
        out[0] = self->channels[index];
        return 0;
    }
    for (i = 0; i < found; i++) {
        if (out[i]) {
            out[i]->flags &= ~0x10;
            out[i]->flags &= ~0x100;
            out[i]->flags |= 0x80;
        }
    }
    if (foundCount) *foundCount = found;
    return 10;
}
