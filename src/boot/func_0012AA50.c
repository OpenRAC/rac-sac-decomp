/* func_0012AA50 -- 376 bytes.
 *
 * A function of the boot executable at 0x0012AA50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Opens a sound track for a movie. Clears the track record, stores the rate,
 * the channel count and the default volume and pan, installs the eight track
 * callbacks, prepares mixing to 48000 Hz stereo and links the track into the
 * list of open tracks. For the first track it registers and starts the mixer
 * callback. Returns 1, or 0 when the callback cannot be registered or started.
 * The bit depth, the flags and the movie passed by the caller are not used.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB2920.c.
 */

typedef struct Bink Bink;

typedef struct {
    unsigned int initial_step;
    unsigned int whole_step;
    unsigned int fraction_even;
    unsigned int fraction;
    unsigned int volume[2];
    unsigned int flags;
} MixInfo;

typedef struct BinkSound BinkSound;

struct BinkSound {
    int (*ready)(BinkSound *sound);
    int (*lock)(BinkSound *sound, unsigned char **buffer, unsigned int *size);
    int (*unlock)(BinkSound *sound, unsigned int filled);
    void (*set_volume)(BinkSound *sound, int volume);
    void (*set_pan)(BinkSound *sound, int pan);
    int (*set_paused)(BinkSound *sound, int pause);
    int (*set_on_off)(BinkSound *sound, int on);
    void (*close)(BinkSound *sound);
    unsigned char fields20[0x3C];
    unsigned int starved;
    int threaded;
    int playing;
    unsigned int latency;
    unsigned char fields6C[4];
    unsigned int rate;
    unsigned int bits;
    unsigned int channels;
    int volume;
    int pan;
    unsigned char fields84[4];
    int paused;
    MixInfo mix;
    BinkSound *previous;
    BinkSound *next;
    unsigned char fieldsB0[0xCC];
};

typedef struct MixRequest MixRequest;

typedef struct SoundCallback {
    int fields00[4];
    unsigned int channel;
    int (*callback)(MixRequest *request);
    struct SoundCallback *previous;
    struct SoundCallback *next;
} SoundCallback;

extern BinkSound *D_001B7970;               /* list of the open sounds */
extern SoundCallback D_00288FC0;
extern int D_00288FE0;
extern void func_001278F8(void *target, int value, unsigned int bytes);
extern void func_00132F88(MixInfo *mix, unsigned int output_rate, unsigned int input_rate,
                          unsigned int output_channels, unsigned int input_channels, unsigned int input_bits);
extern int func_00126648(SoundCallback *callback);
extern int func_00126DD0(SoundCallback *callback);
extern int func_00126808(SoundCallback *callback);
extern int func_0012A730(MixRequest *request);
extern int func_0012ABC8(BinkSound *sound);
extern int func_0012ABD0(BinkSound *sound, unsigned char **buffer, unsigned int *size);
extern int func_0012ABD8(BinkSound *sound, unsigned int filled);
extern void func_0012ABE0(BinkSound *sound, int volume);
extern void func_0012AC18(BinkSound *sound, int pan);
extern int func_0012AC58(BinkSound *sound, int on);
extern int func_0012AC68(BinkSound *sound, int pause);
extern void func_0012AC78(BinkSound *sound);

int func_0012AA50(BinkSound *sound, unsigned int rate, unsigned int bits, unsigned int channels,
                  unsigned int flags, Bink *bink)
{
    func_001278F8(sound, 0, sizeof(*sound));
    sound->bits = 16;
    sound->starved = 0;
    sound->rate = rate;
    sound->channels = channels;
    sound->paused = 0;
    sound->latency = 0;
    sound->threaded = 1;
    sound->playing = 1;
    sound->volume = 0x8000;
    sound->pan = 0x8000;
    sound->ready = func_0012ABC8;
    sound->lock = func_0012ABD0;
    sound->unlock = func_0012ABD8;
    sound->set_volume = func_0012ABE0;
    sound->set_pan = func_0012AC18;
    sound->set_paused = func_0012AC68;
    sound->set_on_off = func_0012AC58;
    sound->close = func_0012AC78;
    func_00132F88(&sound->mix, 48000, rate, 2, channels, 16);
    sound->previous = 0;
    sound->next = D_001B7970;
    if (sound->next == 0) {
        D_00288FC0.channel = D_00288FE0;
        D_00288FC0.callback = func_0012A730;
        if (!func_00126648(&D_00288FC0))
            return 0;
        if (!func_00126DD0(&D_00288FC0)) {
            func_00126808(&D_00288FC0);
            return 0;
        }
    } else {
        sound->next->previous = sound;
    }
    D_001B7970 = sound;
    return 1;
}
