/* RATCHET_ShowPlayer__FP6PLAYERb -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the player's clank pack, heli pack, the player itself and the
 * player's weapon, all with the same show flag.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_03C060.c.
 */

struct PLAYER;

extern void RATCHET_ShowClankPack__FP7RATCHETb(struct PLAYER *self, int show);
extern void RATCHET_ShowHeliPack__FP7RATCHETb(struct PLAYER *self, int show);
extern void PLAYER_ShowPlayer__FP6PLAYERb(struct PLAYER *self, int show);
extern void PLAYER_ShowPlayerWeapon__FP6PLAYERb(struct PLAYER *self, int show);

void RATCHET_ShowPlayer__FP6PLAYERb(struct PLAYER *self, int show)
{
    RATCHET_ShowClankPack__FP7RATCHETb(self, show);
    RATCHET_ShowHeliPack__FP7RATCHETb(self, show);
    PLAYER_ShowPlayer__FP6PLAYERb(self, show);
    PLAYER_ShowPlayerWeapon__FP6PLAYERb(self, show);
}
