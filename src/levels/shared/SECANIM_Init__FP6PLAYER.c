/* SECANIM_Init__FP6PLAYER -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the secondary animation state of the player.
 */

typedef struct {
    char pad_00[0x3DC];
    int unk_3DC;                    /* 0x3DC */
    int unk_3E0;                    /* 0x3E0 */
    int unk_3E4;                    /* 0x3E4 */
    int unk_3E8;                    /* 0x3E8 */
    int unk_3EC;                    /* 0x3EC */
    char pad_3F0[4];
    unsigned char unk_3F4;          /* 0x3F4 */
    unsigned char unk_3F5;          /* 0x3F5 */
} PLAYER;

void SECANIM_Init__FP6PLAYER(PLAYER *player)
{
    player->unk_3EC = 0;
    player->unk_3F4 = 0;
    player->unk_3F5 = 0;
    player->unk_3DC = 0xFFFF;
    player->unk_3E8 = 0x34;
    player->unk_3E0 = 0xFFFF;
    player->unk_3E4 = 0x34;
}
