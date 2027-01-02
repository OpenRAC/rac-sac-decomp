/* Arena1Fan_Update__FP4Mobyf -- 1924 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spins the arena fan up and down and turns its blades. Depending on its phase the
 * fan blows the player upwards, sucks in the player and nearby mobys, or keeps
 * pulling the mobys it has already caught until they are swallowed.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} __attribute__((aligned(16))) MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0xD];
    struct FanParams *params; /* 0x54 */
    void *state; /* 0x58 */
} Moby;

typedef struct SpawnSlot {
    Moby *moby; /* 0x00 */
    void *navigate; /* 0x04 */
    char pad_08[0x18];
} SpawnSlot;

typedef struct FanParams {
    char pad_00[0x4];
    Moby *spawner; /* 0x04 */
} FanParams;

typedef struct VortexData {
    char pad_00[0x300];
} VortexData;

/* A pair of values that turns by a fixed step. */
typedef struct Rotor {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float stepCos; /* 0x08 */
    float stepSin; /* 0x0C */
} Rotor;

typedef struct FanState {
    char pad_00[0x18];
    float speed; /* 0x018 */
    VortexData vortex; /* 0x01C */
    Rotor rotor; /* 0x31C */
    Moby *caught[12]; /* 0x32C */
    unsigned int numCaught; /* 0x35C */
} FanState;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x000 */
    char pad_040[0x70];
    float fallSpeed; /* 0x0B0 */
    char pad_0B4[0x1AC];
    Moby *moby; /* 0x260 */
    int unk_264_0 : 1; /* 0x264 */
    int unk_264_1 : 1;
    int unk_264_2 : 30;
    char pad_268[0x60];
    VEC4 push; /* 0x2C8 */
    char pad_2D8[0x7DC];
    short stateId; /* 0xAB4 */
} PLAYER;

extern PLAYER *g_pRatchetPlayer;
extern const VEC3 G_UpVector;
extern float G_plr_fall_max_sp;

extern float sqrtf(float x);
extern void VEC_rotateMatrix4AroundY__FP7MATRIX4f(MATRIX4 *matrix, float angle);
extern void Arena1Fan_Start__FP4Moby13Arena1FanMode(Moby *self, int mode);
extern void Arena1Fan_BlowEffect__FP4Moby(Moby *self);
extern void SuckCannonVortex_Draw__FP10VortexDataPC4VEC3P4Moby(VortexData *vortex, const VEC3 *pos, Moby *moby);
extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

#define MAX_MOBYS 12
#define SUCK_DISTANCE 3.0f
#define SUCK_RATE (6.0f * (1.0f / 25.0f))

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *direction, float scale)
{
    out->x += direction->x * scale;
    out->y += direction->y * scale;
    out->z += direction->z * scale;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ void Rotate(Rotor *r)
{
    float x = r->stepCos * r->x - r->stepSin * r->y;
    float y = r->stepCos * r->y + r->stepSin * r->x;

    r->x = x;
    r->y = y;
}

void Arena1Fan_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    FanParams *params = self->params;
    FanState *state = self->state;
    PLAYER *player;
    VEC3 pos;
    VEC3 delta;
    float angle;

    if (self->mode == 0) {
        return;
    }
    if (self->mode == 1) {
        state->speed += 0.005f;
        if (state->speed >= 0.25f) {
            state->speed = 0.25f;
            self->mode = 2;
        }
    } else if (self->mode == 3) {
        state->speed -= 0.002f;
        if (state->speed <= 0.0f) {
            state->speed = 0.0f;
            self->mode = 0;
        }
    } else if (self->mode == 4) {
        state->speed -= 0.002f;
        if (state->speed <= 0.0f) {
            state->speed = -state->speed;
            self->mode = 0;
            Arena1Fan_Start__FP4Moby13Arena1FanMode(self, self->phase == 0);
        }
    } else if (self->mode == 5) {
        state->speed = 0.25f;
    }

    Copy3(&pos, (VEC3 *)&self->matrix.pos);
    angle = state->speed;
    if (self->phase == 1) {
        angle = -angle;
    }
    VEC_rotateMatrix4AroundY__FP7MATRIX4f(&self->matrix, angle);
    Copy3((VEC3 *)&self->matrix.pos, &pos);

    player = g_pRatchetPlayer;
    if (self->phase == 0) {
        float lift;

        Arena1Fan_BlowEffect__FP4Moby(self);
        if (player->unk_264_1 || player->stateId == 0x12 || player->stateId == 0x10 || player->stateId >= 0x2D) {
            return;
        }
        lift = 0.6f;
        if (player->fallSpeed < 0.0f) {
            lift += player->fallSpeed / G_plr_fall_max_sp * 1.2f;
        }
        AddScaled((VEC3 *)&player->push, &G_UpVector, state->speed * lift);
    } else if (self->phase == 1) {
        float distance;
        int count;
        int i;
        unsigned int slot;
        SpawnSlot *slots;

        if (self->mode == 2) {
            Rotate(&state->rotor);
        }
        SuckCannonVortex_Draw__FP10VortexDataPC4VEC3P4Moby(&state->vortex, (VEC3 *)&self->matrix.pos, 0);

        Subtract(&delta, (VEC3 *)&self->matrix.pos, (VEC3 *)&player->matrix.pos);
        distance = Length(&delta);
        Scale(&delta, 1.0f / distance);
        if (distance >= SUCK_DISTANCE) {
            float power = state->rotor.x > 1.75f ? state->rotor.x : 0.25f;

            AddScaled((VEC3 *)&player->push, &delta, state->speed * SUCK_RATE * power);
        }

        count = 0;
        slots = params->spawner->state;
        for (slot = 0; slot < MAX_MOBYS; slot++) {
            if (slots[slot].moby != 0) {
                count++;
            }
        }
        for (i = 0; i < count; i++) {
            SpawnSlot *entry = &((SpawnSlot *)params->spawner->state)[i];
            Moby *moby = entry->moby;
            VEC3 toFan;
            float distance;

            if (moby == 0) {
                return;
            }
            Subtract(&toFan, (VEC3 *)&self->matrix.pos, (VEC3 *)&moby->matrix.pos);
            distance = Length(&toFan);
            Scale(&toFan, 1.0f / distance);
            if (distance >= SUCK_DISTANCE) {
                float minPower = 0.25f;

                AddScaled((VEC3 *)&moby->matrix.pos, &toFan, state->speed * SUCK_RATE * *Max(&state->rotor.x, &minPower));
                Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(entry->navigate, &moby->matrix.pos, 0, 4);
            }
        }
    } else if (self->phase == 2) {
        if (state->numCaught == 0) {
            Arena1Fan_Start__FP4Moby13Arena1FanMode(self, 0);
        } else {
            unsigned int i;

            for (i = 0; i < state->numCaught; i++) {
                Moby *moby = state->caught[i];
                float distance;

                Subtract(&delta, (VEC3 *)&self->matrix.pos, (VEC3 *)&moby->matrix.pos);
                distance = Length(&delta);
                Scale(&delta, 1.0f / distance);
                if (distance >= SUCK_DISTANCE) {
                    float minPower = 0.25f;

                    AddScaled((VEC3 *)&moby->matrix.pos, &delta, state->speed * SUCK_RATE * *Max(&state->rotor.x, &minPower));
                } else {
                    MOBY_DestroyMoby__FP4MobybN21(state->caught[i], 1, 1, 1);
                    state->numCaught--;
                    state->caught[i] = state->caught[state->numCaught];
                }
            }
        }
    }
}
