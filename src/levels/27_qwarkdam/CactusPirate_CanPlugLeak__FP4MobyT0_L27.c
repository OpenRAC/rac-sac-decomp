/* CactusPirate_CanPlugLeak__FP4MobyT0 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether this pirate can plug the leak of another one: it is active, in its
 * first mode, not busy with a third pirate and not already plugging.
 */

typedef struct State {
    char pad_00[0x54];
} State;

typedef struct PirateData {
    char pad_00[0x28];
    State *current;                     /* 0x28 */
    char pad_2C[0xC];
    State plugging;                         /* 0x38 */
    char pad_8C[0xC];
    struct Moby *leak;                  /* 0x98 */
} PirateData;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                 /* 0x45 */
    char pad_46[0x12];
    PirateData *data;                   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                 /* 0x64 */
} Moby;

int CactusPirate_CanPlugLeak__FP4MobyT0(Moby *self, Moby *leak)
{
    PirateData *data = self->data;
    State *current = data->current;

    if ((self->flags & 0xF) != 1 || self->mode != 0 || (data->leak != 0 && data->leak != leak)
        || current == &data->plugging) {
        return 0;
    }
    return 1;
}
