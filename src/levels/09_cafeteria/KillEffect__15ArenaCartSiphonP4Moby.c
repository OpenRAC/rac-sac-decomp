/* KillEffect__15ArenaCartSiphonP4Moby -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the siphon's effect: one effect less is alive.
 */

struct Moby;

typedef struct ArenaCartSiphon {
    char pad_00[0x6C];
    int hasEffect;                  /* 0x6C */
} ArenaCartSiphon;

typedef struct SiphonEffects {
    int alive;                      /* 0x00 */
} SiphonEffects;

extern SiphonEffects D_L09_00294EE4;

void KillEffect__15ArenaCartSiphonP4Moby(ArenaCartSiphon *self, struct Moby *effect)
{
    self->hasEffect = 0;
    D_L09_00294EE4.alive--;
}
