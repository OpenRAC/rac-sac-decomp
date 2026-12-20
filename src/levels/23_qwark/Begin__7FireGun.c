/* Begin__7FireGun -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the fire gun: if it is facing the player it switches to firing,
 * otherwise it switches to turning toward the player.
 */

struct FireGun;

extern int IsFacingPlayer__7FireGunPf(struct FireGun *self, float *angle);
extern void SwitchToFire__7FireGun(struct FireGun *self);
extern void SwitchToTurn__7FireGunf(struct FireGun *self, float angle);

void Begin__7FireGun(struct FireGun *self)
{
    float angle = 0.0f;

    if (IsFacingPlayer__7FireGunPf(self, &angle) != 0) {
        SwitchToFire__7FireGun(self);
    } else {
        SwitchToTurn__7FireGunf(self, angle);
    }
}
