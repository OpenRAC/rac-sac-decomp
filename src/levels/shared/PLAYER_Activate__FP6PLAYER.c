/* PLAYER_Activate__FP6PLAYER -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a player the active one: runs the previous player's deactivate
 * callback, switches the global and runs the new player's activate callback.
 */

typedef struct PLAYER PLAYER;

typedef struct {
    char pad_00[0x30];
    void (*activate)(PLAYER *self);     /* 0x30 */
    void (*deactivate)(PLAYER *self);   /* 0x34 */
} PlayerType;

struct PLAYER {
    char pad_00[0x574];
    PlayerType *type;                   /* 0x574 */
};

typedef struct {
    PLAYER *player;                     /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;

void PLAYER_Activate__FP6PLAYER(PLAYER *self)
{
    if (g_pActivePlayer.player != self) {
        if (g_pActivePlayer.player != 0 && g_pActivePlayer.player->type->deactivate != 0) {
            g_pActivePlayer.player->type->deactivate(g_pActivePlayer.player);
        }
        g_pActivePlayer.player = self;
        if (self->type->activate != 0) {
            self->type->activate(self);
        }
    }
}
