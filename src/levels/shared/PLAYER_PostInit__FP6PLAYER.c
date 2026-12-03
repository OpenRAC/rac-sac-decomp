struct Player;

typedef void PlayerCallback(struct Player *player);

struct PlayerCallbacks {
    unsigned char prefix[0x4];
    PlayerCallback *post_init;
};

struct Player {
    unsigned char prefix[0x574];
    const struct PlayerCallbacks *callbacks;
};

void PLAYER_PostInit__FP6PLAYER(struct Player *player)
{
    PlayerCallback *callback = player->callbacks->post_init;

    if (callback != 0)
        callback(player);
}
