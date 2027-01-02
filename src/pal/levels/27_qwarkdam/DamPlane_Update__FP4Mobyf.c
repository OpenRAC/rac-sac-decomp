/* DamPlane_Update__FP4Mobyf -- 1304 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies a requested plane over the dam: it dives in, sprays gas along its way and
 * climbs out again, following the target sideways and pitching with its climb.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;
typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct PlaneState {
    int requests;                   /* 0x00 */
    unsigned int sound;             /* 0x04 */
} PlaneState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    PlaneState *state;              /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern const float D_L27_00340FC8;  /* dive speed */
extern const float D_L27_00340FCC;  /* climb speed */

extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC4 *pos,
    float volume, float pitch, int flag, float f2, float f3, float f4);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC4 *pos);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int now);
extern void DamPlaneGas_RestartEmitter__Ff(float x);
extern void DamPlaneGas_UpdateEmitter__FPC4VEC4(const VEC4 *pos);
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern float sqrtf(float x);

static __inline__ float SmoothLerp(const float *from, const float *to, float t)
{
    float value;

    if (t <= 0.0001f) {
        value = *from;
    } else if (t >= 0.999f) {
        value = *to;
    } else {
        value = (t * t * -2.0f * t + t * t * 3.0f) * (*to - *from) + *from;
    }
    return value;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low) {
        return low;
    }
    if (*value > *high) {
        return high;
    }
    return value;
}

static __inline__ void Set(VEC4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.53674316e-07f)) {
        float inverse = 1.0f / sqrtf(square);

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void DamPlane_Update__FP4Mobyf(Moby *self, float dt)
{
    PlaneState *state = self->state;

    if (self->mode == 0) {
        if (state->requests != 0) {
            self->pos.x = -100.0f;
            self->pos.y = 42.0f;
            state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xD8178AD9, &self->pos, 1.0f, 1.0f, 1,
                1.0f, 1.0f, 1.0f);
            self->mode = 1;
            self->timer = 0.0f;
            self->phase = 0;
            self->flags &= ~0x20;
        }
    } else if (self->mode == 1) {
        float lastHeight;

        if (SOUND_IsHandleValid__FUi(state->sound)) {
            SOUND_SetPosition__FUiPC4VEC3(state->sound, &self->pos);
        }
        lastHeight = self->pos.y;
        if (self->phase == 0) {
            float high = 42.0f;
            float low = 13.5f;

            self->timer += D_L27_00340FC8;
            if (self->timer > 1.0f) {
                self->timer = 1.0f;
            }
            self->pos.y = SmoothLerp(&high, &low, self->timer);
            if (self->timer >= 1.0f) {
                DamPlaneGas_RestartEmitter__Ff(self->pos.x);
                self->phase = 1;
                self->timer = 0.0f;
            }
        } else if (self->phase == 1) {
            DamPlaneGas_UpdateEmitter__FPC4VEC4(&self->pos);
            if (self->pos.x >= 51.258f) {
                self->phase = 2;
                self->timer = 0.0f;
            }
        } else if (self->phase == 2) {
            float low = 13.5f;
            float high = 42.0f;

            self->timer += D_L27_00340FCC;
            if (self->timer > 1.0f) {
                self->timer = 1.0f;
            }
            self->pos.y = SmoothLerp(&low, &high, self->timer);
            if (self->timer >= 1.0f) {
                if (SOUND_IsHandleValid__FUi(state->sound)) {
                    SOUND_StopPositionalSound__FUib(state->sound, 0);
                }
                state->requests--;
                self->mode = 0;
                self->flags |= 0x20;
            }
        }
        {
            const VEC3 *target = GAMETARGET_GetTargetPos__Fv();
            float low = -23.411f;
            float high = 21.803f;

            self->pos.z = *Clamp(&target->z, &low, &high);
        }
        self->pos.x += 50.0f * (1.0f / 25.0f);
        Set(&self->up, 1.0f, self->pos.y - lastHeight, 0.0f);
        Normalize(&self->up);
        Set(&self->right, 0.0f, 0.0f, -1.0f);
        Cross(&self->forward, &self->up, &self->right);
        self->up.x *= 3.0f;
        self->up.y *= 3.0f;
        self->right.z *= 3.0f;
        self->forward.x *= 3.0f;
        self->forward.y *= 3.0f;
    }
}
