/* RATCHET_ModifyHeroJointsInternal__FP4MobyP7RATCHET -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the mixer of the weapon in hand to level of detail 0. The moby passed in
 * is not used.
 */

typedef struct ANIM_Mixer ANIM_Mixer;

typedef struct Moby {
    char pad_00[0x48];
    ANIM_Mixer *mixer;          /* 0x48 */
} Moby;

typedef struct RATCHET {
    char pad_00[0x371];
    unsigned char gadgetInHand; /* 0x371 */
    char pad_372[0x3B4 - 0x372];
    Moby *weapon;               /* 0x3B4 */
} RATCHET;

extern void ANIM_SetMixerLOD__FP10ANIM_Mixeri(ANIM_Mixer *mixer, int lod);

void RATCHET_ModifyHeroJointsInternal__FP4MobyP7RATCHET(Moby *moby, RATCHET *self)
{
    if (self->weapon != 0 && self->gadgetInHand) {
        ANIM_SetMixerLOD__FP10ANIM_Mixeri(self->weapon->mixer, 0);
    }
}
