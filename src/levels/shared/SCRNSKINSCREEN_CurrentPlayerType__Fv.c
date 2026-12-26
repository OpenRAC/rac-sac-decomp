/* SCRNSKINSCREEN_CurrentPlayerType__Fv -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

typedef struct PlayerData {
    char pad[0x44];
    int playerType;
} PlayerData;

typedef struct PLAYER {
    char pad[0x574];
    PlayerData *data;
} PLAYER;

extern PLAYER *g_pActivePlayer;

int SCRNSKINSCREEN_CurrentPlayerType__Fv(void)
{
    return g_pActivePlayer->data->playerType;
}
