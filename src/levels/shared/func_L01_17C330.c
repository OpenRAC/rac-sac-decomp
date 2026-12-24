/* func_L01_17C330 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs an optional callback of the player's gadget state while flag 0x400 of the
 * player is set.
 */

typedef struct PLAYER PLAYER;

typedef struct {
    char pad_00[0x10];
    void (*callback)(PLAYER *player); /* 0x10 */
} GadgetState;

struct PLAYER {
    char pad_000[0x264];
    int flags;              /* 0x264 */
    char pad_268[0x30C];
    GadgetState *gadgets;   /* 0x574 */
};

void func_L01_17C330(PLAYER *player) {
    void (*callback)(PLAYER *player) = player->gadgets->callback;

    if (callback != 0 && (player->flags & 0x400)) {
        callback(player);
    }
}
