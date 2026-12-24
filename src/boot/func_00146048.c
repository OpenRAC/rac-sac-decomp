/* func_00146048 -- 336 bytes.
 *
 * A function of the boot executable at 0x00146048; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks a description and copies it into the object, then resets the
 * position and the index and clears two flag bits. Which channel counts are
 * allowed depends on the type at 0x74: up to the outputs of the system for 0,
 * at least one for 1 to 4, any for 5 and 6, and none for 7. Returns 76 for too
 * many channels, 37 for any other value that is not allowed, otherwise 0.
 */

typedef struct Description {
    char pad_00[0x24];
    int channels;           /* 0x24 */
    char pad_28[0x4C];
    int type;               /* 0x74 */
    int unk_78[5];
} Description;              /* 0x8C */
typedef struct System {
    char pad_000[0x508];
    int outputCount;        /* 0x508 */
} System;
typedef struct Unit {
    char pad_000[0x10];
    System *system;         /* 0x010 */
    char pad_014[0x10];
    unsigned short index;   /* 0x024 */
    char pad_026[0x36];
    Description description; /* 0x05C */
    char pad_0E8[0x18];
    unsigned int position;  /* 0x100 */
    unsigned int flags;     /* 0x104 */
} Unit;

int func_00146048(Unit *self, Description *description)
{
    int outputs;

    if (!description) return 37;
    if (description->channels < 0) return 37;
    outputs = self->system->outputCount;
    switch (description->type) {
    case 0:
        if (description->channels > outputs) return 76;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        if (description->channels == 0) return 37;
        break;
    case 7:
        if (description->channels != 0) return 37;
        break;
    case 5:
    case 6:
        break;
    default:
        return 37;
    }
    self->description = *description;
    self->flags &= ~2;
    self->flags &= ~0x20;
    self->position = 0;
    self->index = 0xFFFF;
    return 0;
}
