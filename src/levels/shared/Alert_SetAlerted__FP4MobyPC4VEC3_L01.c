/* Alert_SetAlerted__FP4MobyPC4VEC3 -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the current frame number and a copy of the target position in the
 * alert state block hanging off the moby.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct AlertState {
    unsigned int frame;     /* 0x00 */
    Vec3 pos;               /* 0x04 */
} AlertState;

typedef struct Moby {
    char pad_00[0x58];
    AlertState *alert;      /* 0x58 */
} Moby;

extern int g_frameCount;

void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *self, const Vec3 *pos)
{
    AlertState *alert = self->alert;
    Vec3 *dst = &alert->pos;

    alert->frame = g_frameCount;
    dst->x = pos->x;
    dst->y = pos->y;
    dst->z = pos->z;
}
