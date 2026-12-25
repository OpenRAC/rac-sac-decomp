/* RATCHET_defaultUpdate__FP7RATCHET -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The hero's default per-frame update: keeps him clear of the camera, runs
 * the ray and sphere collision passes and updates his orientation.
 */

typedef struct PLAYER PLAYER;

typedef struct RATCHET {
    char pad_00[0xAB4];
    short state;                /* 0xAB4 */
} RATCHET;

extern float g_plr_coll_sphr_rad;
extern float g_plr_coll_sphr_y_ofs;
extern float g_plr_coll_sphr_jump_rad_mod;

extern void PLAYER_CollideWithCamera__FP6PLAYERfff(PLAYER *player, float height, float margin, float radius);
extern void PLAYER_CollisionRay__FP6PLAYERff(PLAYER *player, float height, float radius);
extern void RATCHET_CollisionSphere__FP7RATCHETfffii(RATCHET *self, float height, float radius, float jumpScale, int mask, int flags);
extern void RATCHET_CollisionSphere2__FP6PLAYERff(PLAYER *player, float height, float radius);
extern void PLAYER_UpdateOrientation__FP6PLAYER(PLAYER *player);

void RATCHET_defaultUpdate__FP7RATCHET(RATCHET *self)
{
    if (self->state != 1) {
        PLAYER_CollideWithCamera__FP6PLAYERfff((PLAYER *)self, g_plr_coll_sphr_y_ofs, 0.9f, g_plr_coll_sphr_rad);
    }
    PLAYER_CollisionRay__FP6PLAYERff((PLAYER *)self, g_plr_coll_sphr_y_ofs, g_plr_coll_sphr_rad);
    RATCHET_CollisionSphere__FP7RATCHETfffii(self, g_plr_coll_sphr_y_ofs, g_plr_coll_sphr_rad, g_plr_coll_sphr_jump_rad_mod, 0x68, 0);
    RATCHET_CollisionSphere2__FP6PLAYERff((PLAYER *)self, g_plr_coll_sphr_y_ofs, 0.5f);
    PLAYER_UpdateOrientation__FP6PLAYER((PLAYER *)self);
}
