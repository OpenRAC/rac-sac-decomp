/* func_00170D68 -- 160 bytes.
 *
 * A function of the boot executable at 0x00170D68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * When the object has a sound and the function in the sound's table returns
 * nonzero, sets field +0x5C of the object the sound points to. Calls
 * func_0014BD20 for the slots 0 to 3 of its channel, if it has one, then
 * returns the result of func_001727D8.
 */

struct Sound;

struct SoundTable {
    char pad_00[0x18];
    short offset;                       /* 0x18 */
    short unk_1A;
    int (*check)(void *sound);          /* 0x1C */
};

struct Shared {
    char pad_00[0x5C];
    int field_5C;                       /* 0x5C */
};

struct Sound {
    char pad_000[0x130];
    struct SoundTable *table;           /* 0x130 */
    char pad_134[0x10];
    struct Shared *shared;              /* 0x144 */
};

struct Channel {
    char pad_00[0x20];
    int index;                          /* 0x20 */
};

struct Group {
    char pad_000[0x258];
};

struct System {
    char pad_000[0xA88];
    struct Group group;                 /* 0xA88 */
};

struct Voice {
    struct System *system;              /* 0x00 */
    char pad_04[8];
    struct Channel *channel;            /* 0x0C */
    int unk_10;
    struct Sound *sound;                /* 0x14 */
};

extern int func_0014BD20(struct Group *group, int index, int channel);
extern int func_001727D8(struct Voice *self);

int func_00170D68(struct Voice *self)
{
    int i;

    if (self->sound
        && self->sound->table->check((char *)self->sound
                                     + self->sound->table->offset)) {
        if (self->sound->shared)
            self->sound->shared->field_5C = 1;
    }
    if (self->channel) {
        for (i = 0; i < 4; i++)
            func_0014BD20(&self->system->group, i, self->channel->index);
    }
    return func_001727D8(self);
}
