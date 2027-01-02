/* PirateSpawner_Update__FP4Mobyf -- 2232 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a pirate spawner: while idle it waits for its two triggers and timers,
 * while active it puffs smoke, then either spawns a pirate or releases a
 * growing gas cloud that hurts the player and pushes him away.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC4 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct PirateSpawnerParams {
    float spreadAngle;            /* 0x00 */
    float weight0;                /* 0x04 */
    float weight1;                /* 0x08 */
    void *spawnTrigger;           /* 0x0C */
    void *gasTrigger;             /* 0x10 */
    float gasDelayMin;            /* 0x14 */
    float gasDelayMax;            /* 0x18 */
    float spawnDelayMin;          /* 0x1C */
    float spawnDelayMax;          /* 0x20 */
    int maxSpawned;               /* 0x24 */
    int field_28;                 /* 0x28 */
    int field_2C;                 /* 0x2C */
    char field_30[0x34];          /* 0x30 */
    int field_64;                 /* 0x64 */
    char pad_68[4];
    short field_6C;               /* 0x6C */
    unsigned char spawnsPerGroup; /* 0x6E */
} PirateSpawnerParams;

typedef struct PirateSpawnerState {
    char pad_00[8];
    float gasTimer;           /* 0x08 */
    float spawnTimer;         /* 0x0C */
    int spawned;              /* 0x10 */
    float emitCarry;          /* 0x14 */
    float radius;             /* 0x18 */
    float radiusSpeed;        /* 0x1C */
    unsigned int sound;       /* 0x20 */
    unsigned char spawning;   /* 0x24 */
    unsigned char spawnsLeft; /* 0x25 */
} PirateSpawnerState;

typedef struct Moby {
    MATRIX4 matrix;              /* 0x00 */
    char pad_40[5];
    unsigned char mode;          /* 0x45 */
    unsigned char phase;         /* 0x46 */
    char pad_47[0x54 - 0x47];
    PirateSpawnerParams *params; /* 0x54 */
    PirateSpawnerState *state;   /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                 /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                /* 0x260 */
    char pad_264[0x2C8 - 0x264];
    VEC4 push;                 /* 0x2C8 */
} PLAYER;

typedef struct PESTICIDE_ConeUpEmitter {
    VEC3 center;        /* 0x00 */
    float cosMin;       /* 0x0C */
    float field_10;     /* 0x10 */
    const void *config; /* 0x14 */
} PESTICIDE_ConeUpEmitter;

typedef struct PirateSharedExposedData {
    void *field_00; /* 0x00 */
    int field_04;   /* 0x04 */
    int field_08;   /* 0x08 */
    int field_0C;   /* 0x0C */
} PirateSharedExposedData;

typedef struct AttackData {
    float damage;    /* 0x00 */
    char pad_04[8];
    int strength;    /* 0x0C */
    int type;        /* 0x10 */
} AttackData;

typedef struct AccelConfig {
    float acceleration;
    float deceleration;
    float maxSpeed;
} AccelConfig;

extern unsigned int g_frameCount;
extern int G_levelId;
extern int G_invalidSoundHandle;
extern PLAYER *g_pActivePlayer;
extern int D_L23_0020C810;               /* particle system */
extern const char D_L23_00244480[];      /* smoke particles */
extern const char D_L23_00244430[];      /* gas particles */
extern const AccelConfig D_L23_00244420; /* growth of the gas cloud */

extern int rand(void);
extern float floorf(float x);
extern float sqrtf(float x);
extern int KudzuEye_CanItemUpdate__F19KudzuEyeAttackTypesi(int attack, int index);
extern int KudzuScene_IsActive__Fv(void);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const void *trigger);
extern void PirateSpawner_StartGassing__FP4Mobyb(Moby *self, int spawning);
extern void EmitParticles__FiPC23PESTICIDE_ConeUpEmitteriff(int system, const PESTICIDE_ConeUpEmitter *emitter, int count, float age, float step);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *matrix, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *output, const MATRIX4 *input, const MATRIX3 *rotation);
extern struct Moby *PirateShared_Spawn__FPC7MATRIX4P23PirateSharedExposedData10PirateType(const MATRIX4 *matrix, PirateSharedExposedData *data, int type);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration, float deceleration, float maxSpeed);
extern AttackData *ENEMYSTATS_GetAttackData__FUiUiUi(unsigned int mobyType, unsigned int attackType, unsigned int index);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int flag);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * 4.656613e-10f);
}


static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    float x2 = in->row[2].x, y2 = in->row[2].y, z2 = in->row[2].z, w2 = in->row[2].w;
    float x0 = in->row[0].x, y0 = in->row[0].y, z0 = in->row[0].z, w0 = in->row[0].w;
    float x1 = in->row[1].x, y1 = in->row[1].y, z1 = in->row[1].z, w1 = in->row[1].w;
    float x3 = in->row[3].x, y3 = in->row[3].y, z3 = in->row[3].z, w3 = in->row[3].w;

    out->row[2].x = x2;
    out->row[2].y = y2;
    out->row[2].z = z2;
    out->row[2].w = w2;
    out->row[0].x = x0;
    out->row[0].y = y0;
    out->row[0].z = z0;
    out->row[0].w = w0;
    out->row[1].x = x1;
    out->row[1].y = y1;
    out->row[1].z = z1;
    out->row[1].w = w1;
    out->row[3].x = x3;
    out->row[3].y = y3;
    out->row[3].z = z3;
    out->row[3].w = w3;
}

/* Emits rate particles per frame and carries the fraction over. */
static __inline__ void EmitRate(float *carry, int system, const PESTICIDE_ConeUpEmitter *emitter, float rate, float step, float threshold)
{
    float previous = *carry;
    float total = previous + rate;
    float whole = floorf(total);

    if (whole > threshold) {
        EmitParticles__FiPC23PESTICIDE_ConeUpEmitteriff(system, emitter, (int)whole, (1.0f - previous) * step, step);
        *carry = total - whole;
    } else {
        *carry = total;
    }
}

static __inline__ void EmitPesticide(PirateSpawnerState *state, const VEC4 *pos, const void *config, float cosMin, float rate)
{
    PESTICIDE_ConeUpEmitter emitter;

    emitter.center.x = pos->x;
    emitter.center.y = pos->y;
    emitter.center.z = pos->z;
    emitter.field_10 = emitter.center.y;
    emitter.config = config;
    emitter.cosMin = cosMin;
    EmitRate(&state->emitCarry, D_L23_0020C810, &emitter, rate, 1.0f / rate, 0.0f);
}

static __inline__ void GrowCloud(PirateSpawnerState *state)
{
    GU_AccelDescelFrameCorrect__FPffT0fff(&state->radius, 5.0f, &state->radiusSpeed, D_L23_00244420.acceleration, D_L23_00244420.deceleration, D_L23_00244420.maxSpeed);
}

/* Difference of two points on the ground plane. */
static __inline__ void SubFlat(VEC2 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ void AddFlat(VEC4 *out, const VEC2 *v, float scale)
{
    out->x += v->x * scale;
    out->z += v->y * scale;
}

/* Scales v to the given length and returns its former length, 0 when it is too short. */
static __inline__ float SetLength2(VEC2 *v, float newLength)
{
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367432e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = newLength / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

void PirateSpawner_Update__FP4Mobyf(Moby *self, float dt)
{
    PirateSpawnerParams *params = self->params;
    PirateSpawnerState *state = self->state;

    if (params->field_6C >= 0 && !KudzuEye_CanItemUpdate__F19KudzuEyeAttackTypesi(2, -1)) {
        return;
    }
    if (KudzuScene_IsActive__Fv()) {
        return;
    }
    if (self->mode == 0) {
        if (params->spawnTrigger != 0 && (params->maxSpawned < 0 || state->spawned < params->maxSpawned)
            && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->spawnTrigger)) {
            state->spawnTimer -= 1.0f / 25.0f;
            if (state->spawnTimer <= 0.0f || state->spawnsLeft != 0) {
                if (state->spawnsLeft == 0) {
                    state->spawnsLeft = params->spawnsPerGroup;
                }
                PirateSpawner_StartGassing__FP4Mobyb(self, 1);
                state->spawnTimer = RandRange(params->spawnDelayMin, params->spawnDelayMax);
            }
        }
        if (params->gasTrigger != 0 && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->gasTrigger)) {
            state->gasTimer -= 1.0f / 25.0f;
            if (state->gasTimer <= 0.0f) {
                PirateSpawner_StartGassing__FP4Mobyb(self, 0);
                state->gasTimer = RandRange(params->gasDelayMin, params->gasDelayMax);
            }
        }
    } else if (self->mode == 1) {
        int harmful = 1;

        if (self->phase == 0) {
            if (self->timer <= 2.0f) {
                if ((g_frameCount & 0x1F) < 5) {
                    EmitPesticide(state, &self->matrix.row[3], D_L23_00244480, 0.93f, 1.5f);
                }
                harmful = 0;
            } else {
                EmitPesticide(state, &self->matrix.row[3], D_L23_00244480, 0.93f, 1.5f);
            }
            if (!SOUND_IsHandleValid__FUi(state->sound)) {
                state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xD89606EC, &self->matrix.row[3], 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            }
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 4.0f) {
                if (state->spawning && params->spawnTrigger != 0) {
                    MATRIX4 matrix;
                    MATRIX3 rotation;
                    PirateSharedExposedData data;
                    float angle;
                    float chance0;
                    float chance1;

                    CopyMatrix(&matrix, &self->matrix);
                    angle = RandRange(params->spreadAngle, -params->spreadAngle);
                    VEC_ConstructRotYMat3__FP7MATRIX3f(&rotation, angle);
                    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&matrix, &matrix, &rotation);
                    data.field_04 = params->field_28;
                    data.field_0C = params->field_64;
                    data.field_00 = params->field_30;
                    data.field_08 = params->field_2C;
                    chance0 = RandRange(0.0f, 1.0f) * params->weight0;
                    chance1 = RandRange(0.0f, 1.0f) * params->weight1;
                    if (PirateShared_Spawn__FPC7MATRIX4P23PirateSharedExposedData10PirateType(&matrix, &data, chance0 > chance1 ? 0 : 1)) {
                        state->spawned++;
                    }
                    state->spawnsLeft--;
                    self->mode = 0;
                } else {
                    self->timer = 0.0f;
                    self->phase = 1;
                }
                if (SOUND_IsHandleValid__FUi(state->sound)) {
                    SOUND_StopPositionalSound__FUib(state->sound, 0);
                    state->sound = G_invalidSoundHandle;
                }
            }
        } else if (self->phase == 1) {
            EmitPesticide(state, &self->matrix.row[3], D_L23_00244430, 0.67f, 4.0f);
            GrowCloud(state);
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.0f) {
                self->timer = 0.0f;
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            GrowCloud(state);
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.0f) {
                self->mode = 0;
            }
        }
        if (harmful) {
            PLAYER *player = g_pActivePlayer;
            VEC2 away;
            float distance;

            SubFlat(&away, &player->moby->matrix.row[3], &self->matrix.row[3]);
            distance = SetLength2(&away, 1.0f);
            if (distance <= state->radius) {
                AttackData *attack = ENEMYSTATS_GetAttackData__FUiUiUi(0xEBC8BE77, 0x79C55003, G_levelId);

                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(attack->damage, attack->type, attack->strength, &self->matrix.row[3], 0, self, 0);
                if (distance <= 2.5f) {
                    AddFlat(&player->push, &away, 0.25f);
                }
            }
        }
    }
}
