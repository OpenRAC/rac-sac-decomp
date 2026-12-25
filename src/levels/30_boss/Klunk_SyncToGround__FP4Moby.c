/* Klunk_SyncToGround__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts both Klunk and the player down on the ground.
 */

struct Moby;
struct PLAYER;

extern struct PLAYER *g_pActivePlayer;

extern void Klunk_SetToGround__FP4Moby(struct Moby *self);
extern void PLAYER_SnapToGround__FP6PLAYERf(struct PLAYER *player, float height);

void Klunk_SyncToGround__FP4Moby(struct Moby *self)
{
    Klunk_SetToGround__FP4Moby(self);
    PLAYER_SnapToGround__FP6PLAYERf(g_pActivePlayer, 2.0f);
}
