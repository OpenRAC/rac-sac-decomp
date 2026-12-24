/* func_00158800 -- 944 bytes.
 *
 * A function of the boot executable at 0x00158800; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the speaker mode of the system: stores the mode and the number of
 * channels that belongs to it, places the speakers of the modes 2 to 7 with
 * func_0015A0F0 and rebuilds the sorted speaker list. Returns 32 when field
 * 0x10 of the system is set, 0 at once for mode 0, otherwise the result of
 * func_001579C0.
 */

typedef struct System {
    char pad_000[0x10];
    int field_010;          /* 0x010 */
    char pad_014[0x4F4];
    int channelCount;       /* 0x508 */
    char pad_50C[0x478];
    int speakerMode;        /* 0x984 */
} System;

extern int func_001579C0(System *self);
extern int func_0015A0F0(System *self, unsigned int index, float x, float y, int active);

int func_00158800(System *self, unsigned int mode)
{
    if (self->field_010) return 32;
    self->speakerMode = mode;
    switch (mode) {
    case 0:
        return 0;
    case 1:
        self->channelCount = 1;
        break;
    case 2:
        self->channelCount = 2;
        func_0015A0F0(self, 0, -1.0f, 0.0f, 1);
        func_0015A0F0(self, 1, 1.0f, 0.0f, 1);
        break;
    case 3:
        self->channelCount = 4;
        func_0015A0F0(self, 0, -1.0f, 1.0f, 1);
        func_0015A0F0(self, 1, 1.0f, 1.0f, 1);
        func_0015A0F0(self, 4, -1.0f, -1.0f, 1);
        func_0015A0F0(self, 5, 1.0f, -1.0f, 1);
        break;
    case 4:
        self->channelCount = 5;
        func_0015A0F0(self, 0, -1.0f, 1.0f, 1);
        func_0015A0F0(self, 1, 1.0f, 1.0f, 1);
        func_0015A0F0(self, 2, 0.0f, 1.0f, 1);
        func_0015A0F0(self, 4, -1.0f, -1.0f, 1);
        func_0015A0F0(self, 5, 1.0f, -1.0f, 1);
        break;
    case 5:
        self->channelCount = 6;
        func_0015A0F0(self, 0, -1.0f, 1.0f, 1);
        func_0015A0F0(self, 1, 1.0f, 1.0f, 1);
        func_0015A0F0(self, 2, 0.0f, 1.0f, 1);
        func_0015A0F0(self, 4, -1.0f, -1.0f, 1);
        func_0015A0F0(self, 5, 1.0f, -1.0f, 1);
        break;
    case 6:
        self->channelCount = 8;
        func_0015A0F0(self, 0, -1.0f, 1.0f, 1);
        func_0015A0F0(self, 1, 1.0f, 1.0f, 1);
        func_0015A0F0(self, 2, 0.0f, 1.0f, 1);
        func_0015A0F0(self, 4, -1.0f, -1.0f, 1);
        func_0015A0F0(self, 5, 1.0f, -1.0f, 1);
        func_0015A0F0(self, 6, -1.0f, 0.0f, 1);
        func_0015A0F0(self, 7, 1.0f, 0.0f, 1);
        break;
    case 7:
        self->channelCount = 2;
        func_0015A0F0(self, 0, -1.0f, 1.0f, 1);
        func_0015A0F0(self, 1, 1.0f, 1.0f, 1);
        func_0015A0F0(self, 2, 0.0f, 1.0f, 1);
        func_0015A0F0(self, 4, -1.0f, -1.0f, 1);
        func_0015A0F0(self, 5, 1.0f, -1.0f, 1);
        break;
    }
    return func_001579C0(self);
}
