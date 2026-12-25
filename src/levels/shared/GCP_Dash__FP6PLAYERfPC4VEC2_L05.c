/* GCP_Dash__FP6PLAYERfPC4VEC2 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the direction, strength and speed of a dash and enters the dash state.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct PLAYER {
    char pad_000[0xB3C];
    float dashStrength;             /* 0xB3C */
    VEC2 dashDirection;             /* 0xB40 */
    float dashSpeed;                /* 0xB48 */
} PLAYER;

extern void GCP_SetState__FP16GiantClankPlayer11GCP_StateID(PLAYER *self, int state);

static __inline__ void CopyVec2(VEC2 *out, const VEC2 *in)
{
    out->x = in->x;
    out->y = in->y;
}

void GCP_Dash__FP6PLAYERfPC4VEC2(PLAYER *self, float speed, const VEC2 *direction)
{
    self->dashSpeed = speed;
    self->dashStrength = 1.0f;
    CopyVec2(&self->dashDirection, direction);
    GCP_SetState__FP16GiantClankPlayer11GCP_StateID(self, 2);
}
