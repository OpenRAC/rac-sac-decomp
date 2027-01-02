/* FireSnakeOscillator_Update__FP19FireSnakeOscillatorP4VEC3PC4VEC3 -- 228 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances the sideways swing of a fire snake by one rotation step and moves the
 * position along the swing axis.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x;                /* 0x00 */
    float y;                /* 0x04 */
    float cosine;           /* 0x08 */
    float sine;             /* 0x0C */
    VEC3 direction;         /* 0x10 */
    int timer;              /* 0x1C */
} FireSnakeOscillator;

extern void FireSnakeOscillator_Reset__FP19FireSnakeOscillator(FireSnakeOscillator *self);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *up, const VEC3 *reference, const VEC3 *forward);

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    Set(out, a->x + b->x * scale, a->y + b->y * scale, a->z + b->z * scale);
}

void FireSnakeOscillator_Update__FP19FireSnakeOscillatorP4VEC3PC4VEC3(FireSnakeOscillator *self, VEC3 *pos, const VEC3 *up)
{
    VEC3 left;
    float x;
    float y;

    self->timer--;
    if (self->timer <= 0) {
        FireSnakeOscillator_Reset__FP19FireSnakeOscillator(self);
    }
    x = self->x;
    y = self->y;
    self->x = self->cosine * x - self->sine * y;
    self->y = self->cosine * y + self->sine * x;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(&left, &self->direction, up, &self->direction);
    AddScaled(pos, pos, &left, self->y * (135.0f * (1.0f / 25.0f) * (1.0f / 25.0f)));
}
