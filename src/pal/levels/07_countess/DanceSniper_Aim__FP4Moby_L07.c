/* DanceSniper_Aim__FP4Moby -- 612 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the aiming of the sniper: records a point one unit above its position,
 * picks a random start and end offset and a random rate, and plays a sound.
 * The height of that point is stored by the copy and again when it is raised, the
 * x and z of both offsets are stored once as cosine and sine and again after the
 * scaling, and the handle that the sound call returns is dropped.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SniperState {
    char pad_00[0x1C];
    VEC3 origin;                    /* 0x1C */
    VEC3 offset;                    /* 0x28 */
    VEC3 start;                     /* 0x34 */
    VEC3 end;                       /* 0x40 */
    float rate;                     /* 0x4C */
    unsigned int sound;             /* 0x50 */
} SniperState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    SniperState *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct AimSettings {
    float height;                   /* 0x00 */
} AimSettings;

extern AimSettings D_L07_0025B15C;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);

static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    return RandomUnit() * (max - min) + min;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void RandomOffset(VEC3 *out)
{
    float angle = RandomUnit() * 2.0f * 3.14159274f;
    float radius;

    out->x = cosf(angle);
    out->z = sinf(angle);
    radius = RandomRange(-0.25f, 0.25f);
    out->x *= radius;
    out->z *= radius;
}

void DanceSniper_Aim__FP4Moby(Moby *self)
{
    SniperState *state = self->state;

    self->mode = 1;
    self->timer = 0.0f;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 5, 0.125f, 0, 1, self->timer);
    CopyVector(&state->origin, &self->pos);
    state->origin.y += 1.0f;
    RandomOffset(&state->end);
    state->end.y = D_L07_0025B15C.height;
    RandomOffset(&state->start);
    state->start.y = D_L07_0025B15C.height;
    CopyVector(&state->offset, &state->start);
    state->rate = 1.0f / (RandomRange(0.5f, 1.0f) * 25.0f);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x06C5145C, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    self->phase = 0;
}
