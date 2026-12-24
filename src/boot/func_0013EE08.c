/* func_0013EE08 -- 464 bytes.
 *
 * A function of the boot executable at 0x0013EE08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Makes a channel virtual, or removes that mark. To become virtual, a channel
 * with a voice, for which func_00144E48 gives 0, gets a new voice from the object at
 * 0x510 of the system: its settings are saved, the old voice is released,
 * the sound is started again on the new one and the settings are restored.
 * Returns the error code of a step that fails, otherwise 0.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;

typedef struct Output {
    char pad_00[0x18];
    Method *methods;      /* 0x18 */
} Output;

typedef struct System {
    char pad_000[0x510];
    Output *output;       /* 0x510 */
} System;

typedef struct Real {
    char pad_00[0x1C];
    int flags;            /* 0x1C */
} Real;

typedef struct Sound {
    char pad_00[0xA0];
    struct Sound *unk_A0;
} Sound;

typedef struct Settings {
    char pad_00[0x14];
    Sound *sound;         /* 0x14 */
    void *data;           /* 0x18 */
    char pad_1C[8];
    int unk_24;
    char pad_28[0x18];
} Settings;

typedef struct Channel {
    char pad_00[0x2C];
    System *system;       /* 0x2C */
    int realCount;        /* 0x30 */
    Real *reals[16];      /* 0x34 */
    unsigned int handle;  /* 0x74 */
    int flags;            /* 0x78 */
    char pad_7C[0x14];
    void *group;          /* 0x90 */
} Channel;

extern int func_0013EFD8(Channel *channel, Settings *settings);
extern int func_0013FAF8(Channel *channel, Sound *sound, int paused, int reset, int silent);
extern int func_0013FD68(Channel *channel, void *data, int paused, int reset, int silent);
extern int func_001409D0(Channel *channel, int mode);
extern int func_00140E58(Channel *channel, int paused);
extern int func_00143BD8(Channel *channel, Settings *settings);
extern int func_00144E08(Channel *channel, void *group);
extern int func_00144E48(Channel *channel, int *value);

int func_0013EE08(Channel *self, int isVirtual)
{
    if (isVirtual) {
        int value, result;
        if (self->flags & 0x40) return 0;
        result = func_00144E48(self, &value);
        if (result) return result;
        self->flags |= 0x40;
        if (!value && self->reals[0]) {
            Settings settings;
            Real *real;
            void *group;
            int hadFlag = (self->flags & 0x100) != 0;
            Output *output = self->system->output;
            result = output->methods[2].call((char *)output + output->methods[2].delta,
                                             self->reals[0]->flags, &real, 1, 1, 0, 0);
            if (result) return result;
            group = self->group;
            func_00143BD8(self, &settings);
            func_001409D0(self, 16);
            self->realCount = 1;
            self->reals[0] = real;
            if (settings.sound) {
                func_0013FAF8(self, settings.sound->unk_A0, 1, 0, 0);
                func_00144E08(self, group);
                func_0013EFD8(self, &settings);
                self->flags &= 0xFFFFFEFF;
                func_00140E58(self, settings.unk_24);
            } else if (settings.data) {
                func_0013FD68(self, settings.data, 1, 0, 0);
                func_00144E08(self, group);
                func_0013EFD8(self, &settings);
                self->flags &= 0xFFFFFEFF;
                func_00140E58(self, settings.unk_24);
            }
            if (hadFlag) self->flags |= 4;
        }
    } else if (self->flags & 0x40) {
        self->flags &= 0xFFFFFFBF;
    }
    return 0;
}
