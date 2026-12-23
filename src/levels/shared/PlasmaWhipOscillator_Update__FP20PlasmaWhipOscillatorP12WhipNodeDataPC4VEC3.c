/* PlasmaWhipOscillator_Update__FP20PlasmaWhipOscillatorP12WhipNodeDataPC4VEC3 -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the oscillator by one rotation step and pushes the whip node
 * sideways by the current amplitude.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PlasmaWhipOscillator {
    float cosine;     /* 0x00 */
    float sine;       /* 0x04 */
    float stepCosine; /* 0x08 */
    float stepSine;   /* 0x0C */
    VEC3 up;          /* 0x10 */
    int time;         /* 0x1C */
} PlasmaWhipOscillator;

typedef struct WhipNodeData {
    VEC3 pos;      /* 0x00 */
    VEC3 velocity; /* 0x0C */
} WhipNodeData;

extern void PlasmaWhipOscillator_Reset__FP20PlasmaWhipOscillator(PlasmaWhipOscillator *self);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *up, const VEC3 *forward, const VEC3 *upHint);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

void PlasmaWhipOscillator_Update__FP20PlasmaWhipOscillatorP12WhipNodeDataPC4VEC3(PlasmaWhipOscillator *self, WhipNodeData *node, const VEC3 *forward)
{
    VEC3 left;
    float cosine;
    float sine;

    if (--self->time <= 0) {
        PlasmaWhipOscillator_Reset__FP20PlasmaWhipOscillator(self);
    }
    cosine = self->cosine;
    sine = self->sine;
    self->cosine = self->stepCosine * cosine - self->stepSine * sine;
    self->sine = self->stepCosine * sine + self->stepSine * cosine;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(&left, &self->up, forward, &self->up);
    AddScaled(&node->velocity, &left, self->sine * (225.0f * (1.0f / 30.0f) * (1.0f / 30.0f)));
}
