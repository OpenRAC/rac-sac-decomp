/* PLAYER_GetFlags__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the flags of the active player by value.
 */

struct PLAYER;

struct PlayerFlags {
    unsigned char pad00[0x10];
};

extern struct PLAYER *g_pActivePlayer;
extern struct PlayerFlags PLAYER_GetFlags__FP6PLAYER(struct PLAYER *player);

struct PlayerFlags PLAYER_GetFlags__Fv(void)
{
    return PLAYER_GetFlags__FP6PLAYER(g_pActivePlayer);
}
