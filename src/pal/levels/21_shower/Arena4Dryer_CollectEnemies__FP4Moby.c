/* Arena4Dryer_CollectEnemies__FP4Moby -- 1580 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Catches every enemy of the wave that stands in front of the dryer, shows a text for
 * the number caught, and breaks the objects of a list it reaches. As in the retail
 * code, the height of the search point is computed and then replaced by a constant.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    unsigned int id;                /* 0x30 */
} MobyType;

struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
};

typedef struct SpawnSlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x16];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} SpawnSlot;

typedef struct SpawnerState {
    SpawnSlot slots[12];            /* 0x00 */
} SpawnerState;

typedef struct Spawner {
    char pad_00[0x58];
    SpawnerState *state;            /* 0x58 */
} Spawner;

typedef struct DryerParams {
    char pad_00[8];
    Spawner *spawner;               /* 0x08 */
} DryerParams;

typedef struct DryerState {
    char pad_00[0x10];
    Moby *enemies[12];              /* 0x10 */
    float heights[12];              /* 0x40 */
    float radii[12];                /* 0x70 */
    float angles[12];               /* 0xA0 */
    unsigned int enemyCount;        /* 0xD0 */
    unsigned int suckedCount;       /* 0xD4 */
    float emitCount;                /* 0xD8 */
} DryerState;

typedef struct CaughtAnim {
    unsigned int typeId;            /* 0x00 */
    unsigned int anim;              /* 0x04 */
} CaughtAnim;

extern CaughtAnim D_L21_002CC408[5];
extern Moby *D_L21_0028D204;
extern Moby *D_L21_0028D208;

extern float sqrtf(float x);
extern int rand(void);
extern int ArenaAmoeboidSmall_Active__FP4Moby(Moby *moby);
extern void Arena4_EnemyFlingTowel__FP4Moby(Moby *moby);
extern void Arena4_EnemyFlingSudz__FP4Moby(Moby *moby);
extern void Arena4_StartPunishMent__FUi(unsigned int count);
extern void Arena4_DisplayText__FP4VEC3if(VEC3 *pos, int text, float scale);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
                                               float start);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(
    Moby *moby, float amount, int type, int strength, const VEC3 *pos, const VEC3 *direction,
    Moby *attacker);

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *a, float s)
{
    v->x += a->x * s;
    v->y += a->y * s;
    v->z += a->z * s;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.65661287e-10f * range + low;
}

/* Gives a vector the wanted length and returns the one it had. */
static __inline__ float SetLength(VEC3 *v, const float *length)
{
    float old = Length(v);

    Scale(v, *length / old);
    return old;
}

/* Breaks an object that is in front of the dryer and in its range, or very near to it. */
static __inline__ void BreakInReach(Moby *target, const VEC3 *direction, float distance, const VEC3 *forward,
                                    float range, const float *minFacing, const float *nearRange)
{
    float facing = Dot(forward, direction);

    if ((distance < range && facing > *minFacing) || distance < *nearRange) {
        MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(
            target, 1e30f, 10, 4, &target->pos, direction, 0);
    }
}

void Arena4Dryer_CollectEnemies__FP4Moby(Moby *self)
{
    DryerParams *params = self->params;
    DryerState *state = self->state;
    VEC3 pos;
    VEC3 offset;
    Moby *target;
    int i;

    Copy(&pos, &self->pos);
    AddScaled(&pos, &self->up, 5.0f);
    pos.y = 0.1f;

    for (i = 0; i < 12; i++) {
        Moby *moby = params->spawner->state->slots[i].moby;

        if (moby != 0 && (moby->flags & 0xE) == 0) {
            if (moby->type->id == 0xE58DCD01 && moby->type->forms[moby->form].id == 0xEBDE9250)
                continue;
            if (moby->type->id == 0xF1B2B8B2 && !ArenaAmoeboidSmall_Active__FP4Moby(moby))
                continue;
            {
                float distance;
                float facing;

                Subtract(&offset, &moby->pos, &pos);
                distance = Length(&offset);
                Scale(&offset, 1.0f / distance);
                facing = Dot(&self->up, &offset);
                if ((distance < 13.0f && facing > 0.75f) || distance < 3.75f) {
                    unsigned int k;

                    state->enemies[state->enemyCount] = moby;
                    state->heights[state->enemyCount] = 0.0f;
                    state->radii[state->enemyCount] = 0.0f;
                    state->angles[state->enemyCount] = RandomRange(-3.14159274f, 3.14159274f);
                    state->enemyCount++;
                    moby->flags |= 0x10;
                    params->spawner->state->slots[i].flags |= 8;
                    params->spawner->state->slots[i].flags |= 4;
                    for (k = 0; k < 5; k++) {
                        if (D_L21_002CC408[k].typeId == moby->type->id) {
                            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, D_L21_002CC408[k].anim, 0.125f, 0, 1, 0.0f);
                        }
                    }
                    Arena4_EnemyFlingSudz__FP4Moby(moby);
                    Arena4_EnemyFlingTowel__FP4Moby(moby);
                    moby->timer = 33.0f;
                }
            }
        }
    }

    Arena4_StartPunishMent__FUi(state->enemyCount);
    switch (state->enemyCount) {
    case 2:
    case 3:
        Arena4_DisplayText__FP4VEC3if(&self->pos, 0xA8D, 1.0f);
        break;
    case 4:
    case 5:
        Arena4_DisplayText__FP4VEC3if(&self->pos, 0xA8E, 1.33f);
        break;
    case 6:
    case 7:
        Arena4_DisplayText__FP4VEC3if(&self->pos, 0xA8F, 1.66f);
        break;
    case 8:
    case 9:
        Arena4_DisplayText__FP4VEC3if(&self->pos, 0xA90, 2.33f);
        break;
    case 10:
    case 11:
        Arena4_DisplayText__FP4VEC3if(&self->pos, 0xA91, 3.0f);
        break;
    case 12:
        Arena4_DisplayText__FP4VEC3if(&self->pos, 0xA92, 4.0f);
        break;
    }

    for (target = D_L21_0028D204; target != D_L21_0028D208; target++) {
        if (target->flags & 1) {
            float distance;
            float unit = 1.0f;

            Subtract(&offset, &target->pos, &pos);
            distance = SetLength(&offset, &unit);
            {
                float range = 13.0f;
                float minFacing = 0.75f;
                float nearRange = 3.75f;

                BreakInReach(target, &offset, distance, &self->up, range, &minFacing, &nearRange);
            }
        }
    }
}
