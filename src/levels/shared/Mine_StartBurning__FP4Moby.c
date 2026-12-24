/* Mine_StartBurning__FP4Moby -- 1008 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the fire of a burning mine: four scorch marks on the floor, each with its own
 * direction to spread in.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct DecalConfig {
    char pad_00[0x20];
} DecalConfig;

typedef struct DECAL_CSRampEmitter {
    const DecalConfig *config;      /* 0x00 */
    const void *ramp;               /* 0x04 */
    const VEC3 *position;           /* 0x08 */
    const VEC3 *right;              /* 0x0C */
    const VEC3 *forward;            /* 0x10 */
    int field_14;                   /* 0x14 */
} DECAL_CSRampEmitter;

typedef struct MineState {
    char pad_000[0x140];
    VEC3 burnStarts[4];             /* 0x140 */
    VEC3 burnEnds[4];               /* 0x170 */
    float burnTimes[4];             /* 0x1A0 */
    char pad_1B0[0x20];
    unsigned int sound;             /* 0x1D0 */
} MineState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x1C];
    MineState *state;               /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern const SOUND_ASSET_HANDLE D_L03_003DA690;
extern int D_L03_00295BC0;
extern const DecalConfig D_L03_00295C38[];
extern const char D_L03_00295C98[];

extern int rand(void);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h,
    float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern void EmitParticles__FiPC19DECAL_CSRampEmitteriff(int system, const DECAL_CSRampEmitter *emitter,
    int count, float time, float dt);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SubtractScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x - b->x * scale;
    out->y = a->y - b->y * scale;
    out->z = a->z - b->z * scale;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ float RandomRange(float lo, float range)
{
    return rand() * 4.65661287e-10f * range + lo;
}

void Mine_StartBurning__FP4Moby(Moby *self)
{
    MineState *state = self->state;
    unsigned int i;

    MOBY_StopSound__FUi(state->sound);
    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA690,
        1.0f, 1.0f, 1, 1.0f, 0, 0);

    for (i = 0; i < 4; i++) {
        VEC3 position;
        VEC3 right;
        VEC3 forward;
        DECAL_CSRampEmitter emitter;
        float angle;

        Copy(&position, &self->position);
        GU_ClampToFloor__FP4VEC3fPfb(&position, 3.0f, 0, 1);
        position.y += 0.0350000001f;

        angle = RandomRange(-3.14159274f, 6.28318548f);
        Copy(&forward, &G_UpVector);
        VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&forward, &G_LeftVector, &forward, angle);
        Cross(&right, &G_UpVector, &forward);

        emitter.field_14 = 0;
        emitter.config = &D_L03_00295C38[RandomInt(3)];
        emitter.ramp = D_L03_00295C98;
        emitter.position = &position;
        emitter.right = &right;
        emitter.forward = &forward;
        EmitParticles__FiPC19DECAL_CSRampEmitteriff(D_L03_00295BC0, &emitter, 1, 0.0f, 0.0f);

        Copy(&state->burnStarts[i], &position);
        switch (RandomInt(4)) {
        case 0:
            AddScaled(&state->burnEnds[i], &position, &G_LeftVector, 0.6f);
            break;
        case 1:
            SubtractScaled(&state->burnEnds[i], &position, &G_LeftVector, 0.6f);
            break;
        case 2:
            AddScaled(&state->burnEnds[i], &position, &G_AtVector, 0.6f);
            break;
        case 3:
            SubtractScaled(&state->burnEnds[i], &position, &G_AtVector, 0.6f);
            break;
        }
        state->burnTimes[i] = 0.0f;
    }
}
