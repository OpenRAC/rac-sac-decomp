/* ShockBoltData_IsShocking__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether one of the eight shock bolts is active on the given moby.
 */

typedef struct Moby Moby;

typedef struct ShockBoltData {
    char pad_00[0x44];
    const Moby *target;             /* 0x44 */
    char pad_48[0x20];
    int mode;                       /* 0x68, 0 when unused */
} ShockBoltData;

extern ShockBoltData D_L03_003DCFD0[8];

typedef struct Bool {
    unsigned char value;
} Bool;

/* The mode goes by address, as a C++ reference. */
static __inline__ int IsInMode(const ShockBoltData *bolt, const int *mode)
{
    return bolt->mode == *mode;
}

static __inline__ Bool IsShockingMoby(const ShockBoltData *bolt, const Moby *moby)
{
    Bool result;
    int unused = 0;

    result.value = !IsInMode(bolt, &unused) && bolt->target == moby;
    return result;
}

int ShockBoltData_IsShocking__FP4Moby(const Moby *moby)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (IsShockingMoby(&D_L03_003DCFD0[i], moby).value) {
            return 1;
        }
    }
    return 0;
}
