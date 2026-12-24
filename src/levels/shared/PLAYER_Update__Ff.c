/* PLAYER_Update__Ff -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the active player for one frame: the first call only marks the player as
 * started, later ones run the gadget's hook and the player's own update.
 */

typedef struct PLAYER PLAYER;

typedef struct GadgetState {
    char pad_00[0x20];
    void (*preUpdate)(PLAYER *player); /* 0x20 */
} GadgetState;

struct PLAYER {
    char pad_000[0x94];
    unsigned int buttons;           /* 0x094 */
    char pad_098[0x1D0];
    unsigned int flags;             /* 0x268 */
    char pad_26C[0x308];
    GadgetState *gadgets;           /* 0x574 */
};

extern PLAYER *g_pActivePlayer;
extern int D_L01_0027DDBC;
extern void PLAYER_Update__FP6PLAYERf(PLAYER *player, float deltaTime);
extern void func_L01_17C330(PLAYER *player);
extern void func_L01_17D790(PLAYER *player);

void PLAYER_Update__Ff(float deltaTime)
{
    PLAYER *player = g_pActivePlayer;

    if (!(player->flags & 4)) {
        player->flags |= 4;
        return;
    }
    if (player->gadgets->preUpdate != 0) {
        player->gadgets->preUpdate(player);
        if (D_L01_0027DDBC != 0) {
            g_pActivePlayer->buttons = 0;
        }
    }
    PLAYER_Update__FP6PLAYERf(g_pActivePlayer, deltaTime);
    func_L01_17C330(g_pActivePlayer);
    func_L01_17D790(g_pActivePlayer);
}
