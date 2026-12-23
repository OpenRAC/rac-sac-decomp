/* MAGNABOOTS_FaceDamager__FP7RATCHETff -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the movement direction that faces the damage source, for the given
 * duration and speed, and updates the magnaboots movement with it at the
 * player's current speed.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct RATCHET {
    char pad_00[0x134];
    float speed;                /* 0x134 */
} RATCHET;

extern void func_L03_13DC70(RATCHET *self, VEC4 *out, float duration, float speed);
extern void MAGNABOOTS_UpdateMovement__FP7RATCHETP4VEC4f(RATCHET *self, VEC4 *direction, float speed);

void MAGNABOOTS_FaceDamager__FP7RATCHETff(RATCHET *self, float duration, float speed)
{
    VEC4 direction;

    func_L03_13DC70(self, &direction, duration, speed);
    MAGNABOOTS_UpdateMovement__FP7RATCHETP4VEC4f(self, &direction, self->speed);
}
