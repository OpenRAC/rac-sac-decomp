/* PirateCannon_IsPlayerUsable__FP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player may use the cannon: its mode is 0 and it has no gunner.
 */

typedef struct Moby Moby;

typedef struct PirateCannonParams {
    char pad_00[4];
    Moby *gunner;                   /* 0x04 */
} PirateCannonParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    PirateCannonParams *params;     /* 0x54 */
};

/* A truth value of one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

int PirateCannon_IsPlayerUsable__FP4Moby(Moby *moby)
{
    PirateCannonParams *params = moby->params;
    Bool8 usable;

    usable.value = 0;
    if (moby->mode == 0) {
        usable.value = params->gunner == 0;
    }
    return usable.value;
}
