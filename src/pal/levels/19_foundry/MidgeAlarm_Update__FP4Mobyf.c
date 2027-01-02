/* MidgeAlarm_Update__FP4Mobyf -- 492 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns a running alarm around its forward axis and pulses its glow and its light.
 * As in the retail code, the angle is stored before and after it is wrapped, and the position
 * copied with the rest matrix is replaced by the saved one.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                      /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct AlarmState {
    char pad_00[8];
    MATRIX4 restMatrix;             /* 0x08 */
    float angle;                    /* 0x48 */
    float glow;                     /* 0x4C */
    float glowStep;                 /* 0x50 */
} AlarmState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    AlarmState *state;              /* 0x58 */
    char pad_5C[0xC];
    unsigned int glowColor;         /* 0x68 */
} Moby;

extern float floorf(float x);
extern void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(MATRIX4 *m, float x, float y, float z, float angle);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern void LIGHT_DynamicPointLight__FPC4VEC3Uif(const VEC3 *pos, unsigned int color, float radius);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->left.x = in->left.x;
    out->left.y = in->left.y;
    out->left.z = in->left.z;
    out->left.w = in->left.w;
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void RotateAroundAxis(MATRIX4 *m, const VEC4 *axis, float angle)
{
    VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(m, axis->x, axis->y, axis->z, angle);
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

void MidgeAlarm_Update__FP4Mobyf(Moby *self, float dt)
{
    AlarmState *state = self->state;

    if (self->mode == 1) {
        VEC3 pos;

        state->glow += state->glowStep;
        if (state->glow > 1.0f) {
            state->glow = 1.0f;
            state->glowStep = -state->glowStep;
        } else if (state->glow < 0.0f) {
            state->glow = 0.0f;
            state->glowStep = -state->glowStep;
        }

        state->angle += 6.28318548f * (1.0f / 25.0f);
        state->angle = WrapAngle(state->angle);

        CopyVec3(&pos, (VEC3 *)&self->matrix.pos);
        CopyMatrix(&self->matrix, &state->restMatrix);
        RotateAroundAxis(&self->matrix, &self->matrix.forward, state->angle);
        CopyVec3((VEC3 *)&self->matrix.pos, &pos);

        self->glowColor = COLOR_Lerp__FUiUif(0xFF5555BB, 0xFF0000FF, state->glow);
        LIGHT_DynamicPointLight__FPC4VEC3Uif((VEC3 *)&self->matrix.pos, self->glowColor,
            state->glow * 2.0f + 1.0f);
    }
}
