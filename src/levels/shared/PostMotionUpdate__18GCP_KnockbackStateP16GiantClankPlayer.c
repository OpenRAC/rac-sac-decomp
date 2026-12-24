/* PostMotionUpdate__18GCP_KnockbackStateP16GiantClankPlayer -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the knockback counter is running, destroys the buildings around the
 * player.
 */

typedef struct GiantClankPlayer GiantClankPlayer;

typedef struct GCP_KnockbackState {
    char pad_00[0x10];
    int framesLeft;     /* 0x10 */
} GCP_KnockbackState;

extern void GCP_DestroySurroundingBuildings__FP16GiantClankPlayer(GiantClankPlayer *player);

void PostMotionUpdate__18GCP_KnockbackStateP16GiantClankPlayer(GCP_KnockbackState *self, GiantClankPlayer *player)
{
    if (self->framesLeft > 0) {
        GCP_DestroySurroundingBuildings__FP16GiantClankPlayer(player);
    }
}
