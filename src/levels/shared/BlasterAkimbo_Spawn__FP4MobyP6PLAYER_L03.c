/* BlasterAkimbo_Spawn__FP4MobyP6PLAYER -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the second blaster, links it with the player and returns it, or 0 when
 * it could not be created.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x3B8];
    Moby *secondBlaster;            /* 0x3B8 */
} PLAYER;

typedef struct BlasterAkimboState {
    PLAYER *player;                 /* 0x00 */
} BlasterAkimboState;

struct Moby {
    char pad_00[0x58];
    BlasterAkimboState *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
};

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
    const void *matrix, unsigned char group);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);

Moby *BlasterAkimbo_Spawn__FP4MobyP6PLAYER(Moby *blaster, PLAYER *player)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x09F58F29, 0xE997AD78, 0, 0);

    if (moby == 0) {
        return 0;
    }
    moby->state->player = player;
    player->secondBlaster = moby;
    moby->flags |= 0x10;
    WEAPON_GetGroupMask__FRUsUii(&moby->drawFlags, 2, -1);
    return moby;
}
