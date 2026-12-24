/* func_00170A60 -- 608 bytes.
 *
 * A function of the boot executable at 0x00170A60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves the play position of a voice forward by a time in milliseconds. At
 * the ends of the loop it wraps or turns round and counts the loops left; at
 * the end of the sound, or when no loop is left, it clears the flag 0x40.
 * Always returns 0 unless the first call reports an error.
 */

struct System {
    char pad_000[0x520];
    unsigned long long clock;           /* 0x520 */
};

struct Channel {
    char pad_000[0x78];
    unsigned int flags;                 /* 0x078 */
    char pad_07C[0x34];
    unsigned long long startClock;      /* 0x0B0 */
    char pad_0B8[0x18];
    float frequency;                    /* 0x0D0 */
    char pad_0D4[0x70];
    float field_144;                    /* 0x144 */
};

struct Sound {
    char pad_00[0x24];
    unsigned int length;                /* 0x24 */
};

struct Voice {
    struct System *system;              /* 0x00 */
    char pad_04[8];
    struct Channel *channel;            /* 0x0C */
    int unk_10;
    struct Sound *sound;                /* 0x14 */
    int unk_18;
    int mode;                           /* 0x1C */
    unsigned int flags;                 /* 0x20 */
    int unk_24;
    unsigned int position;              /* 0x28 */
    int direction;                      /* 0x2C */
    int loopCount;                      /* 0x30 */
    unsigned int loopStart;             /* 0x34 */
    unsigned int loopLength;            /* 0x38 */
};

extern int func_001727C0(struct Voice *self, int delta);

int func_00170A60(struct Voice *self, int delta)
{
    int result = func_001727C0(self, delta);

    if (result)
        return result;
    if ((self->flags & 0x60) != 0x40)
        return 0;
    if (self->channel->flags & 4)
        return 0;
    if (self->mode < 0)
        return 0;
    if (self->system->clock < self->channel->startClock)
        return 0;

    delta = delta * (int)(self->channel->frequency * self->channel->field_144)
            / 1000;
    if (self->direction == 1)
        delta = -delta;
    if ((int)self->position + delta > 0)
        self->position += delta;
    else
        self->position = 0;

    if (!self->sound)
        return 0;
    if ((self->mode & 2) || ((self->mode & 4) && self->loopCount)) {
        while ((self->channel->frequency > 0.0f
                && self->position >= self->loopStart + self->loopLength)
               || (self->channel->frequency < 0.0f
                   && self->position <= self->loopStart)) {
            if (!self->loopCount) {
                if (!self->direction && self->channel->frequency > 0.0f)
                    self->position = self->loopStart + self->loopLength;
                else
                    self->position = self->loopStart;
                self->flags &= ~0x40;
                break;
            }
            if (self->mode & 2) {
                if (self->channel->frequency > 0.0f)
                    self->position -= self->loopLength;
                else
                    self->position += self->loopLength;
            } else if (self->mode & 4) {
                if (!self->direction)
                    self->direction = 1;
                else
                    self->direction = 0;
                self->position -= delta;
            }
            if (self->loopCount >= 0)
                self->loopCount--;
        }
    } else if (self->position >= self->sound->length) {
        self->position = self->sound->length;
        self->flags &= ~0x40;
    }
    return 0;
}
