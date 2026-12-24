/* PLAYER_UpdateControlsNormal_Analog__FP6PLAYER -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the stick's world direction into the level direction the player steers to,
 * or stops the player when the stick is at rest.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct PLAYER {
    char pad_000[0x80];
    VEC4 stickDir;                  /* 0x080 */
    float stickStrength;            /* 0x090 */
    char pad_094[0x74];
    VEC4 controlDir;                /* 0x108 */
    char pad_118[0x20];
    float speed;                    /* 0x138 */
    char pad_13C[0x28];
    float controlStrength;          /* 0x164 */
} PLAYER;

extern const VEC4 G_AtVector;
extern float sqrtf(float x);
extern void PLAYER_GainDampControlDirStr__FP6PLAYER(PLAYER *player);

static __inline__ void CopyVector(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Normalize(VEC4 *out, const VEC4 *in)
{
    float len2;
    float inv;

    len2 = in->x * in->x + in->y * in->y + in->z * in->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

void PLAYER_UpdateControlsNormal_Analog__FP6PLAYER(PLAYER *self)
{
    VEC4 direction = self->stickDir;

    self->controlStrength = self->stickStrength;
    if (self->controlStrength != 0.0f) {
        direction.y = 0.0f;
        Normalize(&self->controlDir, &direction);
    } else {
        self->speed = 0.0f;
        CopyVector(&self->controlDir, &G_AtVector);
    }
    PLAYER_GainDampControlDirStr__FP6PLAYER(self);
}
