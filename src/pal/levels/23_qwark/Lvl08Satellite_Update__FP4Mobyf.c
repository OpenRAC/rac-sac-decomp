/* Lvl08Satellite_Update__FP4Mobyf -- 1028 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Pulses the glow of the satellite faster as it loses health and ends its shaking.
 * Once destroyed it shakes the camera and throws explosions around for two
 * seconds, then damages the kudzu arm and goes away. The original also tests the
 * timer against its upper limit while the timer falls, and so does this source.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SatelliteState {
    char pad_00[0x8];
    float health;                   /* 0x08 */
    unsigned char shaking;          /* 0x0C */
    signed char shakeFrames;        /* 0x0D */
} SatelliteState;

typedef struct Moby Moby;

typedef struct SatelliteParams {
    Moby *kudzuArm;                 /* 0x00 */
} SatelliteParams;

typedef struct MATRIX4 {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
} MATRIX4;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    unsigned char fading;           /* 0x46 */
    char pad_47[0xD];
    SatelliteParams *params;        /* 0x54 */
    SatelliteState *state;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
};

typedef struct Color {
    unsigned char c[4];
} Color;

typedef struct ApeObj {
    char pad_000[0x130];
    Color color;                    /* 0x130 */
} ApeObj;

extern unsigned int g_frameCount;
extern unsigned int D_L23_00340D14;
extern ApeObj *D_L23_0020C740;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos,
    float volume, float pitch, int positional, float a, float b, float c);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void Lvl08Satellite_Shake__FP4Moby(Moby *self);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern void CAMSHAKE_RandomImpulse__Fff(float a, float b);
extern void KudzuArm_Damage__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

/* A direction spread evenly over the unit sphere. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float c;
    float s;
    float r;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }
    r = sqrtf(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

static __inline__ float RandomRange(float min, float max)
{
    return (float)rand() * 4.656612873077393e-10f * (max - min) + min;
}

static __inline__ void MultiplyAdd(VEC3 *out, const VEC3 *base, const VEC3 *v, float scale)
{
    float x = v->x * scale;
    float y = v->y * scale;
    float z = v->z * scale;

    out->x = base->x + x;
    out->y = base->y + y;
    out->z = base->z + z;
}

/* Sets off an explosion at a random place around the satellite. */
static __inline__ void EmitExplosion(const Moby *self)
{
    VEC3 point;

    RandomDirection(&point);
    MultiplyAdd(&point, &self->matrix.pos, &point, RandomRange(0.0f, 2.0f));
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(39, &point);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x4DA2883D, &point, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}

static __inline__ float Lerp(float from, float to, float t)
{
    return t * (to - from) + from;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetColor(ApeObj *object, Color color)
{
    object->color = color;
}

void Lvl08Satellite_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    SatelliteParams *params = self->params;
    SatelliteState *state = self->state;

    if (self->mode == 0) {
        float rate = Lerp(10.0f / 25.0f, 2.0f / 3.0f / 25.0f, state->health / 30.0f);

        if (self->fading) {
            self->timer -= rate;
            if (self->timer > 1.0f) {
                self->timer = 1.0f;
            }
            if (self->timer <= 0.0f) {
                self->timer = 0.0f;
                self->fading = !self->fading;
            }
        } else {
            self->timer += rate;
            if (self->timer >= 1.0f) {
                self->timer = 1.0f;
                self->fading = 1;
            }
        }
        D_L23_00340D14 = MU_LerpColor__FUiUif(0xFF000000, 0xFF0000BF, self->timer);
        if (state->shaking == 1) {
            if (--state->shakeFrames <= 0) {
                Copy(&self->matrix.pos, &LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->pos);
                state->shaking = 0;
            } else {
                Lvl08Satellite_Shake__FP4Moby(self);
            }
        }
    } else {
        CAMSHAKE_RandomImpulse__Fff(40.0f, 100.0f);
        if ((g_frameCount & 0xF) == 0) {
            EmitExplosion(self);
        }
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 2.0f) {
            KudzuArm_Damage__FP4Moby(params->kudzuArm);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
    if (D_L23_0020C740 != 0) {
        ApeObj *object = D_L23_0020C740;
        unsigned int value = D_L23_00340D14;
        Color color;

        color.c[0] = value;
        color.c[1] = value >> 8;
        color.c[2] = value >> 16;
        color.c[3] = value >> 24;
        SetColor(object, color);
    }
}
