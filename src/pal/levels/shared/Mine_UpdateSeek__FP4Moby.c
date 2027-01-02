/* Mine_UpdateSeek__FP4Moby -- 800 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a mine towards its target, gathering speed, and detonates it when it
 * comes close enough, touches an enemy or runs out of time.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category; /* 0x4B */
} MobyType;

typedef struct MineState {
    char pad_00[4];
    struct Moby *target; /* 0x04 */
    char pad_08[0x24];
    unsigned int effects[4]; /* 0x2C */
    float speed;         /* 0x3C */
    int level;           /* 0x40 */
    char pad_44[0x18C];
    unsigned int sound;  /* 0x1D0 */
} MineState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;            /* 0x30 */
    char pad_3C[4];
    MobyType *type;      /* 0x40 */
    char pad_44[1];
    unsigned char mode;  /* 0x45 */
    char pad_46[0x12];
    MineState *state;    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;  /* 0x64 */
    char pad_68[8];
    float timer;         /* 0x70 */
} Moby;

extern const float D_L03_002D76B8[];
extern const float D_L03_002D7698[];
extern SOUND_ASSET_HANDLE D_L03_003DA6E0;

extern float sqrtf(float x);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float volume,
    float pitch, int b, float distance, unsigned char c, int d);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern Moby *MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(const VEC3 *pos, float radius,
    int a, int b, int c, int category, unsigned int flags);
extern void Mine_Detonate__FP4Mobyf(Moby *self, float damage);
extern void Mine_UpdateMeshGroup__FP4MobyUi(Moby *self, unsigned int group);
extern void Mine_UpdateMinePosition_Ground__FP4Moby(Moby *self);
extern void Mine_UpdateSeekEffects__FP4MobyPUi(Moby *self, unsigned int *effects);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void ScaleTo(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Normalize(VEC3 *v)
{
    float lengthSquared = LengthSquared(v);
    float length;

    if (lengthSquared < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(lengthSquared);
    Scale(v, 1.0f / length);
    return length;
}

void Mine_UpdateSeek__FP4Moby(Moby *self)
{
    MineState *state = self->state;
    float damage = D_L03_002D76B8[state->level];
    float radius;
    float distance;
    float step;
    VEC3 direction;
    VEC3 move;
    VEC3 pos;
    Moby *hit;

    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        Mine_Detonate__FP4Mobyf(self, damage);
        MOBY_StopSound__FUi(state->sound);
        return;
    }
    if (state->target->flags & 0xE) {
        self->mode = 1;
        self->timer = 1500.0f;
        Mine_UpdateMeshGroup__FP4MobyUi(self, 1);
        MOBY_StopSound__FUi(state->sound);
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA6E0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        return;
    }

    Subtract(&direction, &state->target->pos, &self->pos);
    direction.y = 0.0f;
    radius = D_L03_002D7698[state->level];
    if (LengthSquared(&direction) <= radius * radius) {
        MOBY_StopSound__FUi(state->sound);
        Mine_Detonate__FP4Mobyf(self, damage);
        return;
    }

    distance = Normalize(&direction);
    step = state->speed;
    if (distance < step)
        step = distance;
    if (state->speed < 11.0f / 25.0f) {
        state->speed += 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        if (state->speed > 11.0f / 25.0f)
            state->speed = 11.0f / 25.0f;
    }
    ScaleTo(&move, &direction, step);
    Add(&pos, &self->pos, &move);
    Copy(&self->pos, &pos);

    hit = MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(&self->pos, radius, 0x69, 1, 0xFFFF, 1, 0);
    if (hit != 0) {
        if (hit->type->category == 2) {
            MOBY_StopSound__FUi(state->sound);
            Mine_Detonate__FP4Mobyf(self, damage);
            return;
        }
        GU_DamageBreakables__FPC4VEC3fUi(&self->pos, radius, 0);
    }
    Mine_UpdateMinePosition_Ground__FP4Moby(self);
    Mine_UpdateSeekEffects__FP4MobyPUi(self, state->effects);
}
