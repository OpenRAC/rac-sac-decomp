/* RATCHET_ModifyHeroJoints__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Joint callback of the hero moby: passes the player that owns its mixer on.
 */

typedef struct RATCHET RATCHET;

typedef struct ANIM_Mixer {
    char pad_00[0xB8];
    RATCHET *player;            /* 0xB8 */
} ANIM_Mixer;

typedef struct Moby {
    char pad_00[0x48];
    ANIM_Mixer *mixer;          /* 0x48 */
} Moby;

extern void RATCHET_ModifyHeroJointsInternal__FP4MobyP7RATCHET(Moby *moby, RATCHET *self);

void RATCHET_ModifyHeroJoints__FP4Moby(Moby *moby)
{
    RATCHET *player = moby->mixer->player;

    if (player != 0) {
        RATCHET_ModifyHeroJointsInternal__FP4MobyP7RATCHET(moby, player);
    }
}
