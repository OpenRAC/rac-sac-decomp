struct Player;

typedef void PlayerCallback(struct Player *player, int visible);

struct PlayerCallbacks {
    unsigned char prefix[0x28];
    PlayerCallback *show_all;
};

struct Player {
    unsigned char prefix[0x574];
    const struct PlayerCallbacks *callbacks;
};

void PLAYER_ShowPlayerAll__FP6PLAYERb(struct Player *player, int visible)
{
    PlayerCallback *callback = player->callbacks->show_all;

    if (callback != 0)
        callback(player, visible);
}
