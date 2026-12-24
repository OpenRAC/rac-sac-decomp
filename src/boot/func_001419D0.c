/* func_001419D0 -- 364 bytes.
 *
 * A function of the boot executable at 0x001419D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores up to 16 input levels of a channel. When one of them changed, or none
 * was ever set (flag 0x80), it applies the volume again and then the pan, the
 * speaker levels or the rows of the level table, after the mode in use.
 * Returns 76 for more than 16 levels, 37 without levels, otherwise 0. The game
 * takes the number of rows, not the number of inputs, as the length of a row.
 */

typedef struct System {
    char pad_000[0x504];
    int inputCount;
    int outputCount;
} System;
typedef struct Channel {
    char pad_000[0x2C];
    System *system;
    char pad_030[0x48];
    unsigned int flags;
    int mode;
    char pad_080[0x4C];
    float volume;
    char pad_0D0[4];
    float pan;
    float speakers[8];
    float inputs[16];
    float *levels;
} Channel;

extern int func_00140FC0(Channel *self, float volume, int update);
extern int func_001411D8(Channel *self, float pan, int update);
extern int func_001414B0(Channel *self, float a, float b, float c, float d, float e, float f, float g, float h, int update);
extern int func_00141708(Channel *self, int row, float *levels, int count, int update);

int func_001419D0(Channel *self, float *levels, int count)
{
    int i;
    int row;
    int changed;
    if (count > 16) return 76;
    if (!levels) return 37;
    changed = 0;
    for (i = 0; i < count; i++) {
        if (self->inputs[i] != levels[i]) changed++;
        self->inputs[i] = levels[i];
    }
    if (!changed && (self->flags & 0x80)) return 0;
    self->flags |= 0x80;
    func_00140FC0(self, self->volume, 0);
    if (self->mode == 0) {
        func_001411D8(self, self->pan, 1);
    } else if (self->mode == 1) {
        func_001414B0(self, self->speakers[0], self->speakers[1], self->speakers[2], self->speakers[3],
            self->speakers[4], self->speakers[5], self->speakers[6], self->speakers[7], 1);
    } else if (self->mode == 2 && self->levels) {
        for (row = 0; row < self->system->outputCount; row++) {
            func_00141708(self, row, self->levels + row * self->system->outputCount, self->system->inputCount, 1);
        }
    }
    return 0;
}
