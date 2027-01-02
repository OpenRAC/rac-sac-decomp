/* GadgetBotWheel_Update__FP4Mobyf -- 1620 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fades the gadget bot wheel in and out, creates its support and its navigation
 * avoid box, and lets a player standing under it start it. A running wheel is
 * turned with the player's speed, with a sound that follows that speed.
 *
 * The retail code stores the height of the point under the player twice: first
 * as it is copied, then raised by a quarter.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC4 row[3];                /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct ApeInstance {
    char pad_00[0xA0];
    unsigned long long unk_A0 : 41;     /* 0xA0 */
    unsigned long long alpha : 8;
    unsigned long long unk_A6 : 15;
} ApeInstance;

typedef struct Moby Moby;

typedef struct NavAvoid {
    float data[33];
} NavAvoid;

typedef struct WheelState {
    char pad_00[0xC];
    Moby *player;               /* 0x0C */
    Moby *support;              /* 0x10 */
    NavAvoid avoid;             /* 0x14 */
    char pad_98[8];
    unsigned int sound;         /* 0xA0 */
    unsigned char avoidAdded;   /* 0xA4 */
} WheelState;

struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[5];
    unsigned char mode;         /* 0x45 */
    char pad_46[6];
    ApeInstance *object;        /* 0x4C */
    char pad_50[4];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    unsigned int blendColor;    /* 0x68 */
    char pad_6C[4];
    float fade;                 /* 0x70 */
    char pad_74[2];
    unsigned char drawDistance; /* 0x76 */
    char pad_77[4];
    unsigned char unk_7B;       /* 0x7B */
};

extern const VEC3 D_L04_002CCFD8;
extern const VEC3 D_L04_002CCFE8;

extern float sqrtf(float x);
extern Moby *GadgetBot_GetPlayer__Fv(void);
extern Moby *GadgetBotController_GetNavAvoids__Fv(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void GadgetBotWheel_SetSupportPos__FP4Moby(Moby *self);
extern void GadgetBotWheel_UpdateAvoid__FP4Moby(Moby *self);
extern void GadgetBotWheel_Moved__FP4Moby(Moby *self);
extern int GadgetBotWheel_CanMove__FP4Mobyb(Moby *self, int forward);
extern int GadgetBot_StartWheel__FP4MobyT0PC4VEC3(Moby *bot, Moby *wheel, const VEC3 *offset);
extern int GadgetBot_GetWheelSpeed__FP4MobyPf(Moby *bot, float *speed);
extern int IntersectDownRayWithUniformOBB__FPfPC4VEC3fT1N41f(float *t, const VEC3 *from, float length, const VEC3 *center, const VEC3 *size, const VEC3 *right, const VEC3 *up, const VEC3 *forward, float scale);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern unsigned int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);
extern void SOUND_SetPitchScale__FUif(unsigned int handle, float scale);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *output, const MATRIX4 *input, const MATRIX3 *rotation);

static __inline__ void SetBlendAlpha(ApeInstance *self, unsigned char alpha)
{
    self->alpha = alpha;
}

static __inline__ int IsNearZero(float x)
{
    return __builtin_fabsf(x) <= 1e-5f;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return t * (b - a) + a;
}

static __inline__ float SquareLength(const VEC4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float square = SquareLength(v);

    if (!(square < 9.5367431640625e-7f)) {
        float scale = 1.0f / sqrtf(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ NavAvoid **At(NavAvoid **list, int index)
{
    return &list[index];
}

/* A collection keeps its list in its params and the length of it in its mode. */
static __inline__ void AddAvoid(Moby *avoids, NavAvoid *avoid)
{
    *At(avoids->params, avoids->mode) = avoid;
    avoids->mode++;
}

/* The speed at which the linked player turns the wheel; the link goes by reference. */
static __inline__ int GetSpeed(Moby *const *player, float *speed)
{
    return GadgetBot_GetWheelSpeed__FP4MobyPf(*player, speed);
}

static __inline__ void StopSound(WheelState *state)
{
    if (state->sound != 0) {
        SOUND_StopPositionalSound__FUib(state->sound, 0);
        state->sound = 0;
    }
}

void GadgetBotWheel_Update__FP4Mobyf(Moby *self, float dt)
{
    Moby *player = GadgetBot_GetPlayer__Fv();
    WheelState *state = self->state;
    int alpha = (int)(self->fade * -170.0f) + 255;

    self->flags |= 0x40;
    self->blendColor = (alpha << 24) | 0xFFFFFF;
    if (self->object != 0) {
        SetBlendAlpha(self->object, alpha);
    }
    if (state->support != 0) {
        state->support->flags |= 0x40;
        state->support->blendColor = self->blendColor;
        if (state->support->object != 0) {
            SetBlendAlpha(state->support->object, alpha);
        }
    }
    if (state->support == 0) {
        state->support = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x69657FF4, 0x5A89E576, &self->matrix, 1);
        state->support->unk_7B = self->unk_7B;
        GadgetBotWheel_SetSupportPos__FP4Moby(self);
        self->drawDistance = 10;
    }
    if (!state->avoidAdded) {
        Moby *avoids = GadgetBotController_GetNavAvoids__Fv();

        if (avoids != 0) {
            GadgetBotWheel_UpdateAvoid__FP4Moby(self);
            AddAvoid(avoids, &state->avoid);
            state->avoidAdded = 1;
        }
    }
    if (self->mode == 0) {
        self->fade -= 2.0f * (1.0f / 25.0f);
        if (self->fade < 0.0f) {
            self->fade = 0.0f;
        }
        if (player != 0) {
            VEC3 pos;
            float t;
            unsigned char hit;

            Copy(&pos, &player->matrix.pos);
            pos.y += 0.25f;
            hit = IntersectDownRayWithUniformOBB__FPfPC4VEC3fT1N41f(&t, &pos, 0.25f, (VEC3 *)&self->matrix.pos, &D_L04_002CCFD8,
                (VEC3 *)&self->matrix.right, (VEC3 *)&self->matrix.up, (VEC3 *)&self->matrix.forward, SquareLength(&self->matrix.right));
            if (hit && GadgetBot_StartWheel__FP4MobyT0PC4VEC3(player, self, &D_L04_002CCFE8)) {
                self->mode = 1;
                state->player = player;
            }
        }
        StopSound(state);
    } else {
        float speed;
        float angle;
        unsigned char still;

        self->fade += 2.0f * (1.0f / 25.0f);
        if (self->fade > 1.0f) {
            self->fade = 1.0f;
        }
        speed = 0.0f;
        if (!GetSpeed(&state->player, &speed)) {
            self->mode = 0;
            return;
        }
        if (!GadgetBotWheel_CanMove__FP4Mobyb(self, speed < 0.0f ? 0 : 1)) {
            StopSound(state);
            return;
        }
        still = IsNearZero(speed);
        if (!still) {
            if (state->sound == 0) {
                state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x15CA6DF8, 0x9E0B6B17, (VEC3 *)&self->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            } else {
                SOUND_SetPosition__FUiPC4VEC3(state->sound, (VEC3 *)&self->matrix.pos);
                if (speed < 0.0f) {
                    SOUND_SetPitchScale__FUif(state->sound, Lerp(1.0f, 0.8f, __builtin_fabsf(speed)));
                } else {
                    SOUND_SetPitchScale__FUif(state->sound, Lerp(1.0f, 1.2f, speed));
                }
            }
        } else {
            StopSound(state);
        }
        angle = speed * 0.2f;
        still = IsNearZero(angle);
        if (!still) {
            MATRIX3 rotation;

            VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (VEC3 *)&self->matrix.right, angle);
            VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
            Normalize(&self->matrix.forward);
            Cross(&self->matrix.right, &self->matrix.up, &self->matrix.forward);
            self->matrix.right.w = 0.0f;
            Normalize(&self->matrix.right);
            Cross(&self->matrix.up, &self->matrix.forward, &self->matrix.right);
            self->matrix.up.w = 0.0f;
        }
        GadgetBotWheel_Moved__FP4Moby(self);
    }
}
