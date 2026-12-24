/* func_0011D4B0 -- 464 bytes.
 *
 * A function of the boot executable at 0x0011D4B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the sound tracks of a movie on or off and returns 1 when at least one
 * track plays afterwards. The sound callback is suspended while the tracks are
 * switched. When a track stops and sound was on, its ring is emptied and,
 * except on the first frame of a movie without the extra setting, refilled
 * with the track's lead-in amount of silence, split in two when it wraps. When
 * sound starts again, the timeline values are cleared so that timing starts
 * over.
 *
 * The refill compares the byte count that was just cleared with the lead-in
 * amount and adds to it afterwards; the retail code does the same.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkSetSoundOnOff.c.
 */

typedef struct BinkSound BinkSound;

struct BinkSound {
    unsigned char fields00[0x18];
    int (*set_on_off)(BinkSound *, int);
    unsigned char fields1c[0x0c];
    unsigned int capacity;
    unsigned char *start;
    unsigned char *end;
    unsigned char *write;
    unsigned char *read;
    void *decoder;
    unsigned int buffered;
    unsigned char fields44[8];
    unsigned int silence;
    unsigned char fields50[0x12c];
};

typedef struct {
    unsigned char fields00[0x0c];
    unsigned int frame;
    unsigned char fields10[0x258];
    unsigned int timeline_start;
    unsigned char fields26c[0x1c];
    unsigned int sound_on;
    unsigned char fields28c[0x48];
    int preload_sound;
    unsigned char fields2d8[0x10];
    unsigned int track_count;
    unsigned char fields2ec[4];
    BinkSound *tracks;
    unsigned char fields2f4[0x34];
    unsigned int timeline_adjustment;
    unsigned char fields32c[4];
    unsigned int timing_counter;
    unsigned char fields334[0x0c];
    unsigned char sound_callback[0x40];
} Bink;

extern int D_001B2D30;
extern void func_00122000(int handler, void *state);
extern void func_00122010(int handler, void *state);
extern void func_001278F8(void *target, int value, unsigned int bytes);

static __inline__ void ResetRing(Bink *bink, BinkSound *sound)
{
    sound->buffered = 0;
    sound->write = sound->start;
    sound->read = sound->start;
    if (bink->frame != 1 || bink->preload_sound == 1) {
        if (sound->buffered < sound->silence) {
            unsigned int bytes = sound->silence - sound->buffered;

            sound->read -= bytes;
            if (sound->read < sound->start) {
                unsigned int part = sound->start - sound->read;

                sound->read += sound->capacity;
                func_001278F8(sound->start, 0, bytes - part);
                func_001278F8(sound->read, 0, part);
            } else {
                func_001278F8(sound->read, 0, bytes);
            }
            sound->buffered += bytes;
        }
    }
}

int func_0011D4B0(Bink *bink, int on)
{
    unsigned int i;
    int result = 0;

    if (bink) {
        int suspended = 0;

        for (i = 0; i < bink->track_count; i++) {
            if (bink->tracks[i].set_on_off) {
                int playing;

                if (!suspended) {
                    suspended = 1;
                    func_00122000(D_001B2D30, bink->sound_callback);
                }
                playing = bink->tracks[i].set_on_off(&bink->tracks[i], on != 0);
                if (playing)
                    result = 1;
                if (!playing) {
                    if (bink->sound_on) {
                        ResetRing(bink, &bink->tracks[i]);
                        bink->sound_on = 0;
                    }
                } else if (!bink->sound_on) {
                    bink->sound_on = 1;
                    bink->timeline_start = 0;
                    bink->timeline_adjustment = 0;
                    bink->timing_counter = 0;
                }
            }
        }
        if (suspended)
            func_00122010(D_001B2D30, bink->sound_callback);
    }
    return result;
}
