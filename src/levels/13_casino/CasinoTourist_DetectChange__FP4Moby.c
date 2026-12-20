/* CasinoTourist_DetectChange__FP4Moby -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports a change when the tourist is facing the active player, is within
 * four units of the player, and either the player is changing into a disguise
 * or the tourist is the holo-monocle mark.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PowerupHealthVehicle_CheckPlayerStatus__FP4MobyP6PLAYER.c.
 */

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;

struct Moby {
    char pad_00[0x30];          /* position vector at 0x30 */
};

struct PLAYER {
    char pad_00[0x30];          /* position vector at 0x30 */
};

extern PLAYER *g_pActivePlayer;
extern int CasinoTourist_FacingPlayer__FP4Moby(Moby *self);
extern int CLANK_IsChangingIntoDisguise__FP6PLAYER(PLAYER *player);
extern int HoloMonocleMark_AmITheMark__FP4Moby(Moby *self);

int CasinoTourist_DetectChange__FP4Moby(Moby *self)
{
    PLAYER *player;
    float *pa;
    float *pb;
    float dx;
    float dy;
    float dz;
    int r;

    r = 0;
    if (CasinoTourist_FacingPlayer__FP4Moby(self)) {
        player = g_pActivePlayer;
        pa = (float *)((char *)self + 0x30);
        pb = (float *)((char *)player + 0x30);
        dx = pa[0] - pb[0];
        dy = pa[1] - pb[1];
        dz = pa[2] - pb[2];
        if (dx * dx + dy * dy + dz * dz < 16.0f) {
            if (CLANK_IsChangingIntoDisguise__FP6PLAYER(player) || HoloMonocleMark_AmITheMark__FP4Moby(self)) {
                r = 1;
            }
        }
    }
    return r;
}
