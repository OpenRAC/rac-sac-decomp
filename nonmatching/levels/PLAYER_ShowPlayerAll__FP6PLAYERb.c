/* LEVEL1.REL 0x17B858, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x17B868 (44 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Player;

typedef void PlayerCallback(struct Player *player, unsigned char visible);

struct PlayerCallbacks {
    unsigned char prefix[0x28];
    PlayerCallback *show_all;
};

struct Player {
    unsigned char prefix[0x574];
    const struct PlayerCallbacks *callbacks;
};

void PLAYER_ShowPlayerAll__FP6PLAYERb(struct Player *player, unsigned char visible)
{
    PlayerCallback *callback = player->callbacks->show_all;

    if (callback != 0)
        callback(player, visible);
}
