/* RATCHET_GetWorldDir__FP7RATCHETR4VEC4ff -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a stick position into a world direction and returns how far the stick
 * is pushed, with a dead zone that depends on what Ratchet is doing.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct RATCHET {
    char pad_00[0x3BC];
    int anim;                   /* 0x3BC */
    char pad_3C0[0xAB4 - 0x3C0];
    short state;                /* 0xAB4 */
} RATCHET;

extern float D_L03_00295FB8;

extern float sqrtf(float x);
extern void PLAYER_GetWorldDir__FP6PLAYERR4VEC4ff(RATCHET *self, VEC4 *dir, float x, float y);

float RATCHET_GetWorldDir__FP7RATCHETR4VEC4ff(RATCHET *self, VEC4 *dir, float x, float y)
{
    float length;
    float deadZone;

    PLAYER_GetWorldDir__FP6PLAYERR4VEC4ff(self, dir, x, y);
    length = 0.0f;
    if (x != 0.0f || y != 0.0f) {
        length = sqrtf(x * x + y * y);
        if (length > 1.0f) {
            length = 1.0f;
        }
        deadZone = 0.15f;
        if (self->state == 0) {
            deadZone = 0.2f;
        } else if (self->anim == 1 || self->anim == 2) {
            deadZone = 0.1f;
        }
        if (length < deadZone) {
            return 0.0f;
        }
        if (self->anim == 3 && length > D_L03_00295FB8 - 0.5f) {
            length = 1.0f;
        }
    }
    return length;
}
