/* RecordPlaybackData__18ApeInputDeviceBase -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the state of the device to the record file, or reads it back from the
 * file during playback.  Only the low half of the flag word is recorded, and the
 * results of the file methods are not used.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct ApeFile {
    char pad_000[0x110];
    const VMethod *vtbl;                    /* 0x110 */
} ApeFile;

typedef struct ApeInputRecorder {
    int unk_00;                             /* 0x00 */
    ApeFile *file;                          /* 0x04 */
    int mode;                               /* 0x08 */
} ApeInputRecorder;

typedef struct ApeInputDeviceBase {
    int flags;                              /* 0x00 */
    char pad_04[8];
    unsigned int buttons;                   /* 0x0C */
    char pad_10[0x0C];
    float analog[24];                       /* 0x1C */
    unsigned int unk_7C;                    /* 0x7C */
} ApeInputDeviceBase;

extern ApeInputRecorder D_FE_00248058;

static __inline__ void ReadFile(ApeFile *file, void *data, unsigned int size)
{
    file->vtbl[3].func((char *)file + file->vtbl[3].delta, data, size, 0);
}

static __inline__ void WriteFile(ApeFile *file, const void *data, unsigned int size)
{
    file->vtbl[4].func((char *)file + file->vtbl[4].delta, data, size, 0);
}

void RecordPlaybackData__18ApeInputDeviceBase(ApeInputDeviceBase *self)
{
    ApeFile *file = D_FE_00248058.file;

    if (file != 0) {
        switch (D_FE_00248058.mode) {
        case 1:
            WriteFile(file, &self->flags, sizeof(unsigned short));
            WriteFile(file, self->analog, sizeof(self->analog));
            WriteFile(file, &self->unk_7C, sizeof(self->unk_7C));
            WriteFile(file, &self->buttons, sizeof(self->buttons));
            break;
        case 2:
            ReadFile(file, &self->flags, sizeof(unsigned short));
            ReadFile(file, self->analog, sizeof(self->analog));
            ReadFile(file, &self->unk_7C, sizeof(self->unk_7C));
            ReadFile(file, &self->buttons, sizeof(self->buttons));
            break;
        }
    }
}
