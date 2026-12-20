/* MOBY_SpawnBolts__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * For a moby whose type has kind 1, calls the registered callback once and
 * then marks the moby's flags with bit 0x20000.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_082460.c.
 */

typedef void (*MobyCallback)(void *moby);

struct MobyType {
    char pad_00[0x4B];
    unsigned char kind_4b;      /* 0x4B */
};

struct Moby {
    char pad_00[0x40];
    struct MobyType *type_40;   /* 0x40 */
    char pad_44[0x20];
    unsigned int flags_64;      /* 0x64 */
};

extern MobyCallback D_L01_00254FA8;

void MOBY_SpawnBolts__FP4Moby(struct Moby *moby)
{
    MobyCallback cb;

    if (moby->type_40->kind_4b == 1) {
        cb = D_L01_00254FA8;
        if (cb != 0 && (moby->flags_64 & 0x20000) == 0) {
            cb(moby);
            moby->flags_64 = moby->flags_64 | 0x20000;
        }
    }
}
