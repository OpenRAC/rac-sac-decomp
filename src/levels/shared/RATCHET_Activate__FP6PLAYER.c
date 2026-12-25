/* RATCHET_Activate__FP6PLAYER -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Activates Ratchet: sets the sound falloff, registers him as
 * an enemy target and shows him.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x2A4 - 0x264];
    int enemyTarget;            /* 0x2A4 */
    char pad_2A8[0x570 - 0x2A8];
    int unk_570;                /* 0x570 */
} PLAYER;

extern void SOUND_SetGlobalFalloffScale__Ff(float scale);
extern int ENEMYTARGET_AddTarget__FP4Moby(Moby *moby);
extern void RATCHET_ShowPlayer__FP6PLAYERb(PLAYER *self, int show);

void RATCHET_Activate__FP6PLAYER(PLAYER *self)
{
    SOUND_SetGlobalFalloffScale__Ff(2.0f);
    self->enemyTarget = ENEMYTARGET_AddTarget__FP4Moby(self->moby);
    RATCHET_ShowPlayer__FP6PLAYERb(self, 1);
    self->unk_570 = 0;
}
