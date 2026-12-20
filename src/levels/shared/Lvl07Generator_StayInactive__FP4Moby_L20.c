/* Lvl07Generator_StayInactive__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 and flags the generator's state byte when the generator is
 * inactive; otherwise returns 0.
 */

struct Lvl07GeneratorData {
    unsigned char pad_00[0x40];
    unsigned char state;                /* 0x40 */
};

struct Moby {
    unsigned char pad_00[0x58];
    struct Lvl07GeneratorData *data;    /* 0x58 */
};

extern int Lvl07Generator_IsInactive__FP4Moby(struct Moby *self);

int Lvl07Generator_StayInactive__FP4Moby(struct Moby *self)
{
    struct Lvl07GeneratorData *data = self->data;

    if (!Lvl07Generator_IsInactive__FP4Moby(self)) {
        return 0;
    }
    data->state = 1;
    return 1;
}
