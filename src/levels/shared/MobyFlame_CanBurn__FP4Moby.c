/* MobyFlame_CanBurn__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns whether a moby can be set on fire: its type is not fireproof and it is
 * alive and in the world.
 */

typedef struct MobyInfo {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyInfo;

typedef struct MobyType {
    char pad_00[0x10];
    MobyInfo *info;                 /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[4];
    void *sub;                      /* 0x48 */
    char pad_4C[0x18];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct Bool8 {
    unsigned char value;
} Bool8;

static __inline__ Bool8 IsAlive(const Moby *moby)
{
    Bool8 alive;

    alive.value = moby->sub != 0 && (moby->flags & 0x4007) == 1;
    return alive;
}

int MobyFlame_CanBurn__FP4Moby(Moby *moby)
{
    if (moby->type->info->flags & 0x2002) {
        return 0;
    }
    return IsAlive(moby).value;
}
