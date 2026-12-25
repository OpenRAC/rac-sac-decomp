/* GLOBALVARS_GetPlayerMaxLevel__FP6PLAYER -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the highest level the hero can reach, which depends on the hero and
 * on whether the game is being replayed.
 */

typedef struct PlayerInfo {
    char pad_00[0x44];
    int slot;                               /* 0x44 */
} PlayerInfo;

typedef struct PLAYER {
    char pad_00[0x574];
    PlayerInfo *info;                       /* 0x574 */
    char pad_578[0x1FC];
    int level;                              /* 0x774 */
} PLAYER;

extern int D_L01_00293E60[2];
extern int D_L01_00293E68[2];
extern int GLOBALVARS_GetReplayCount__Fv(void);

int GLOBALVARS_GetPlayerMaxLevel__FP6PLAYER(PLAYER *player)
{
    int replays = GLOBALVARS_GetReplayCount__Fv();

    switch (player->info->slot) {
    case 0:
        return D_L01_00293E60[replays < 2 ? replays : 1];
    case 1:
        return D_L01_00293E68[replays < 2 ? replays : 1];
    }
    return 0;
}
