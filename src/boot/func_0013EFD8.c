/* func_0013EFD8 -- 588 bytes.
 *
 * A function of the boot executable at 0x0013EFD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets all values of a channel again, from the channel itself and from a
 * block of saved settings: volume, frequency, pan or levels or level matrix,
 * position and velocity, further settings, and four sets of 76 bytes that are read
 * and written back. At the end the callback of the channel is called.
 * The game finds a row of the level matrix by multiplying its number by the
 * number of rows, not of columns. Always returns 0.
 */

typedef struct Vector {
    float x, y, z;
} Vector;

typedef struct System {
    char pad_000[0x504];
    int columns;          /* 0x504 */
    int rows;             /* 0x508 */
} System;

typedef struct Settings {
    float *matrix;        /* 0x00 */
    int unk_04;
    int unk_08;
    int unk_0C;
    char pad_10[0xC];
    int unk_1C;
    int unk_20;
    char pad_24[0xC];
    void *unk_30;
    int unk_34;
} Settings;

typedef struct Properties {
    char pad_00[0x44];
    unsigned int flags;   /* 0x44 */
    char pad_48[4];
} Properties;

typedef struct Channel {
    char pad_000[0x2C];
    System *system;       /* 0x02C */
    char pad_030[0x44];
    unsigned int handle;  /* 0x074 */
    char pad_078[4];
    int levelMode;        /* 0x07C */
    char pad_080[0x30];
    int unk_B0;
    int unk_B4;
    char pad_0B8[0x14];
    float volume;         /* 0x0CC */
    float frequency;      /* 0x0D0 */
    float pan;            /* 0x0D4 */
    float levels[8];      /* 0x0D8 */
    char pad_0F8[0x40];
    float *matrix;        /* 0x138 */
    char pad_13C[0xC];
    Vector position;      /* 0x148 */
    Vector velocity;      /* 0x154 */
    char pad_160[0x54];
    int (*callback)(unsigned int handle, int kind, int a, int b); /* 0x1B4 */
} Channel;

extern int func_00140810(Channel *channel, int a, int b);
extern int func_00140FC0(Channel *channel, float volume, int unk);
extern int func_001411D8(Channel *channel, float pan, int unk);
extern int func_00141340(Channel *channel, int a, int b, int c);
extern int func_001414B0(Channel *channel, float a, float b, float c, float d,
                         float e, float f, float g, float h, int unk);
extern int func_00141708(Channel *channel, int row, float *levels, int count, int unk);
extern int func_00141B40(Channel *channel, int mute);
extern int func_00141C68(Channel *channel, Vector *position, Vector *velocity);
extern int func_00142690(Channel *channel, int a, int b);
extern int func_00142C28(Channel *channel, void *unit);
extern int func_00142DE0(Channel *channel, int a);
extern int func_00143250(Channel *channel, int a, int b, int c, int d);
extern int func_00144028(Channel *channel, float frequency);
extern int func_00144CC8(Channel *channel, Properties *properties);
extern int func_00144D68(Channel *channel, Properties *properties);
extern int func_00144E48(Channel *channel, int *value);
extern int func_001452F0(Channel *channel, int a);
extern void *func_001848AC(void *dest, int value, unsigned int size);

int func_0013EFD8(Channel *self, Settings *settings)
{
    int i;

    func_00142DE0(self, settings->unk_34);
    func_00140FC0(self, self->volume, 0);
    func_00144028(self, self->frequency);
    if (self->levelMode == 0) {
        func_001411D8(self, self->pan, 1);
    } else if (self->levelMode == 1) {
        func_001414B0(self, self->levels[0], self->levels[1], self->levels[2],
                      self->levels[3], self->levels[4], self->levels[5],
                      self->levels[6], self->levels[7], 1);
    } else if (self->levelMode == 2) {
        self->matrix = settings->matrix;
        if (self->matrix) {
            for (i = 0; i < self->system->rows; i++) {
                func_00141708(self, i, self->matrix + i * self->system->rows,
                              self->system->columns, 1);
            }
        }
    }
    func_00141C68(self, &self->position, &self->velocity);
    func_00141340(self, 1, self->unk_B4, self->unk_B0);
    func_00142690(self, settings->unk_04, 2);
    func_00143250(self, settings->unk_08, 2, settings->unk_0C, 2);
    func_001452F0(self, settings->unk_1C);
    func_00141B40(self, settings->unk_20);
    for (i = 0; i < 4; i++) {
        Properties properties;
        func_001848AC(&properties, 0, sizeof(properties));
        properties.flags |= 16 << i;
        func_00144D68(self, &properties);
        func_00144CC8(self, &properties);
    }
    if (settings->unk_30) func_00142C28(self, settings->unk_30);
    if (self->callback) {
        int value;
        func_00144E48(self, &value);
        self->callback(self->handle, 1, value != 0, 0);
    }
    func_00140810(self, 0, 0);
    return 0;
}
