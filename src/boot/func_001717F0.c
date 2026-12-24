/* func_001717F0 -- 1220 bytes.
 *
 * A function of the boot executable at 0x001717F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the levels of a voice for eight speakers: front left, front right,
 * centre, low frequency, back left, back right, side left and side right; the
 * names follow from the places used here. Only a volume and a place are set,
 * through two virtual functions of the voice. A voice that plays
 * one of several channels takes the level and the place of the speaker of its
 * number; with the mode bit 0x10000000 all are at the centre, with 0x20000000
 * they alternate between left and right. A sound of one channel takes the sum
 * of the levels, at most 1, and the place that follows from their differences.
 * Returns 0.
 */

typedef struct Voice Voice;

typedef struct {
    short delta;
    short index;
    int (*call)(void *self, float volume);
} VolumeMethod;

typedef struct {
    short delta;
    short index;
    int (*call)(void *self, float x, float y);
} PlaceMethod;

typedef struct {
    char pad_00[0x78];
    VolumeMethod setVolume;     /* 0x78 */
    char pad_80[8];
    PlaceMethod setPlace;       /* 0x88 */
} Methods;

typedef struct Sound Sound;

struct Sound {
    char pad_00[0x40];
    int channels;               /* 0x40 */
    char pad_44[0x10];
    unsigned int mode;          /* 0x54 */
    char pad_58[0x48];
    Sound *parent;              /* 0xA0 */
};

typedef struct {
    char pad_00[0x80];
    int channels;               /* 0x80 */
} Unit;

typedef struct {
    char pad_00[0xCC];
    float volume;               /* 0xCC */
} Channel;

struct Voice {
    int unk_00;
    int number;                 /* 0x04 */
    int unk_08;
    Channel *channel;           /* 0x0C */
    int unk_10;
    Sound *sound;               /* 0x14 */
    Unit *unit;                 /* 0x18 */
    char pad_1C[0x30];
    Methods *methods;           /* 0x4C */
};

#define SET_VOLUME(self, volume) \
    ({ \
        VolumeMethod *method = &(self)->methods->setVolume; \
        method->call((char *)(self) + method->delta, volume); \
    })
#define SET_PLACE(self, x, y) \
    ({ \
        PlaceMethod *method = &(self)->methods->setPlace; \
        method->call((char *)(self) + method->delta, x, y); \
    })
#define CLAMP(v) ((v) < -1.0f ? -1.0f : (v) > 1.0f ? 1.0f : (v))

int func_001717F0(Voice *self, float frontLeft, float frontRight, float centre, float lowFrequency,
                  float backLeft, float backRight, float sideLeft, float sideRight)
{
    int channels;

    if (self->sound) {
        if (self->sound->parent) {
            channels = self->sound->parent->channels;
        } else {
            channels = self->sound->channels;
        }
    } else if (self->unit) {
        channels = self->unit->channels;
    } else {
        channels = 0;
    }

    if (channels > 1) {
        if (self->sound->mode & 0x10000000) {
            SET_PLACE(self, 0.0f, 1.0f);
            SET_VOLUME(self, centre * self->channel->volume);
        } else if (self->sound->mode & 0x20000000) {
            switch (self->number % 2) {
            case 0:
                SET_PLACE(self, -1.0f, 1.0f);
                SET_VOLUME(self, frontLeft * self->channel->volume);
                break;
            case 1:
                SET_PLACE(self, 1.0f, 1.0f);
                SET_VOLUME(self, frontRight * self->channel->volume);
                break;
            }
        } else {
            switch (self->number) {
            case 0:
                SET_PLACE(self, -1.0f, 1.0f);
                SET_VOLUME(self, frontLeft * self->channel->volume);
                break;
            case 1:
                SET_PLACE(self, 1.0f, 1.0f);
                SET_VOLUME(self, frontRight * self->channel->volume);
                break;
            case 2:
                SET_PLACE(self, 0.0f, 1.0f);
                SET_VOLUME(self, centre * self->channel->volume);
                break;
            case 3:
                SET_PLACE(self, 0.0f, 0.0f);
                SET_VOLUME(self, lowFrequency * self->channel->volume);
                break;
            case 4:
                SET_PLACE(self, -1.0f, -1.0f);
                SET_VOLUME(self, backLeft * self->channel->volume);
                break;
            case 5:
                SET_PLACE(self, 1.0f, -1.0f);
                SET_VOLUME(self, backRight * self->channel->volume);
                break;
            case 6:
                SET_PLACE(self, -1.0f, 0.0f);
                SET_VOLUME(self, sideLeft * self->channel->volume);
                break;
            case 7:
                SET_PLACE(self, 1.0f, 0.0f);
                SET_VOLUME(self, sideRight * self->channel->volume);
                break;
            }
        }
    } else {
        float total = 0.0f;
        float x = 0.0f;
        float y = 0.0f;

        total += frontLeft;
        total += frontRight;
        total += centre;
        total += lowFrequency;
        total += backLeft;
        total += backRight;
        total += sideLeft;
        total += sideRight;
        x -= frontLeft;
        x += frontRight;
        x -= backLeft;
        x += backRight;
        x -= sideLeft;
        x += sideRight;
        y += frontLeft;
        y += frontRight;
        y += centre;
        y -= backLeft;
        y -= backRight;
        if (total > 1.0f) total = 1.0f;
        SET_VOLUME(self, total * self->channel->volume);
        SET_PLACE(self, CLAMP(x), CLAMP(y));
    }
    return 0;
}
