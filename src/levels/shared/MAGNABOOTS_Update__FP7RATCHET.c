/* MAGNABOOTS_Update__FP7RATCHET -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame magnaboots update for the player: runs the substate update and
 * the collision sphere, push, camera and orientation steps, tests the secondary
 * fire unless the state word at 0xAB6 is 4, then changes substates and
 * recalculates the speed.
 */

struct RATCHET;
struct PLAYER;

extern float g_plr_coll_sphr_y_ofs;
extern float g_plr_coll_sphr_rad;

extern void MAGNABOOTS_UpdateSubstates__FP7RATCHET(struct RATCHET *self);
extern void MAGNABOOTS_CollisionSphere__FP7RATCHETff(struct RATCHET *self, float yofs, float rad);
extern void MAGNABOOTS_UpdatePushStrength__FP6PLAYER(struct PLAYER *player);
extern void MAGNABOOTS_HandleCamera__FP6PLAYER(struct PLAYER *player);
extern void MAGNABOOTS_UpdateOrientation__FP6PLAYER(struct PLAYER *player);
extern void MAGNABOOTS_TestSecFireWeapon__FP7RATCHET(struct RATCHET *self);
extern void MAGNABOOTS_changeSubstates__FP7RATCHET(struct RATCHET *self);
extern void MAGNABOOTS_CalcSpeed__FP7RATCHET(struct RATCHET *self);

struct RATCHET {
    char pad_000[0xAB6];
    short state_AB6;            /* 0xAB6 */
};

void MAGNABOOTS_Update__FP7RATCHET(struct RATCHET *self)
{
    MAGNABOOTS_UpdateSubstates__FP7RATCHET(self);
    MAGNABOOTS_CollisionSphere__FP7RATCHETff(self, g_plr_coll_sphr_y_ofs, g_plr_coll_sphr_rad);
    MAGNABOOTS_UpdatePushStrength__FP6PLAYER((struct PLAYER *)self);
    MAGNABOOTS_HandleCamera__FP6PLAYER((struct PLAYER *)self);
    MAGNABOOTS_UpdateOrientation__FP6PLAYER((struct PLAYER *)self);
    if (self->state_AB6 != 4) {
        MAGNABOOTS_TestSecFireWeapon__FP7RATCHET(self);
        MAGNABOOTS_changeSubstates__FP7RATCHET(self);
    }
    MAGNABOOTS_CalcSpeed__FP7RATCHET(self);
}
