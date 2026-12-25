/* FinalBossFightController_PlacePlayerForRushSequence__FP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the player to the arena marker for the rush sequence.
 */

typedef struct BossParams {
    char pad_00[0x4];
    struct Moby *klunk; /* 0x04 */
    struct Moby *kingpin; /* 0x08 */
    struct Moby *roboRatchet; /* 0x0C */
    struct Moby *nefarious; /* 0x10 */
    struct Moby *arena; /* 0x14 */
} BossParams;

typedef struct Moby {
    char pad_00[0x54];
    BossParams *params; /* 0x54 */
} Moby;


struct PLAYER;

extern struct PLAYER *g_pActivePlayer;
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(struct PLAYER *player, const void *matrix);

void FinalBossFightController_PlacePlayerForRushSequence__FP4Moby(Moby *self)
{
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, self->params->arena);
}
