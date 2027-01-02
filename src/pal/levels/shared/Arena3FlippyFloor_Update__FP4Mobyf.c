/* Arena3FlippyFloor_Update__FP4Mobyf -- 988 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Waits for the delay of the floor, then turns it by its speed until half a turn is done
 * and carries the linked moby along; the player and the enemies are kept off meanwhile.
 * The search for an enemy on the floor has no effect: the flip starts whatever it finds.
 * The results of the two calls that move a point out of the trigger are not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;
typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

typedef struct Moby Moby;

typedef struct Trigger Trigger;

typedef struct SpawnSlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} SpawnSlot;

typedef struct SpawnerState {
    SpawnSlot slots[12];            /* 0x00 */
} SpawnerState;

typedef struct FlippyFloorParams {
    Moby *rider;                    /* 0x00 */
    Trigger *keepOut;               /* 0x04 */
    Trigger *zone;                  /* 0x08 */
    Moby *spawner;                  /* 0x0C */
} FlippyFloorParams;

typedef struct FlippyFloorState {
    float angle;                    /* 0x00 */
    float speed;                    /* 0x04 */
    float delay;                    /* 0x08 */
    MATRIX4 start;                  /* 0x0C */
    MATRIX43 riderLocal;            /* 0x4C */
    unsigned char flipped;          /* 0x7C */
} FlippyFloorState;

typedef struct CollisionInfo {
    char pad_00[0x28];
    void (*moved)(Moby *moby);      /* 0x28 */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision;       /* 0x10 */
} MobyType;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[1];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    FlippyFloorParams *params;      /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float time;                     /* 0x70 */
};

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x00 */
} PLAYER;

typedef struct MATRIX3 {
    VEC4 row[3];
} MATRIX3;

extern PLAYER *g_pActivePlayer;
extern int rand(void);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern int TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(const Trigger *trigger, float *x, float *z);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix3__FP7MATRIX4PC7MATRIX3PC7MATRIX4(MATRIX4 *out, const MATRIX3 *a, const MATRIX4 *b);
extern void MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(MATRIX4 *out, const MATRIX43 *a, const MATRIX4 *b);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

#define DEGREES(x) ((x) * 3.14159265f / 180.0f)

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return rand() * (1.0f / 2147483648.0f) * range + min;
}

/* A random speed in one of two directions. */
static __inline__ float RandomTurn(float min, float max, int directions)
{
    float range = max - min;
    float extra = rand() * (1.0f / 2147483648.0f) * range;
    float direction = rand() % directions * 2.0f + -1.0f;

    return (extra + min) * direction;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *m)
{
    out->row[2].x = m->row[2].x;
    out->row[2].y = m->row[2].y;
    out->row[2].z = m->row[2].z;
    out->row[2].w = m->row[2].w;
    out->row[0].x = m->row[0].x;
    out->row[0].y = m->row[0].y;
    out->row[0].z = m->row[0].z;
    out->row[0].w = m->row[0].w;
    out->row[1].x = m->row[1].x;
    out->row[1].y = m->row[1].y;
    out->row[1].z = m->row[1].z;
    out->row[1].w = m->row[1].w;
    out->row[3].x = m->row[3].x;
    out->row[3].y = m->row[3].y;
    out->row[3].z = m->row[3].z;
    out->row[3].w = m->row[3].w;
}

/* Picks how fast, which way round and how soon the floor turns next. */
static __inline__ void PickFlip(FlippyFloorState *state)
{
    state->angle = 0.0f;
    state->speed = RandomTurn(DEGREES(120.0f) * (1.0f / 25.0f), DEGREES(180.0f) * (1.0f / 25.0f), 2);
    state->delay = RandomRange(0.0f, 1.0f);
}

static __inline__ void NotifyMoved(Moby *moby)
{
    if (moby->type->collision->moved != 0) {
        moby->type->collision->moved(moby);
    }
}

static __inline__ Moby *GetSpawned(Moby *spawner, unsigned int index)
{
    SpawnerState *state = spawner->state;

    return state->slots[index].moby;
}

void Arena3FlippyFloor_Update__FP4Mobyf(Moby *self, float dt)
{
    FlippyFloorParams *params = self->params;
    FlippyFloorState *state = self->state;

    switch ((int)self->mode) {
    case 0:
        break;
    case 1: {
        unsigned int i;

        state->delay -= dt;
        if (state->delay > 0.0f) {
            return;
        }
        self->time += dt;
        if (self->time >= 7.0f) {
            self->time = 0.0f;
            self->mode = 0;
            MOBY_DestroyMoby__FP4MobybN21(params->rider, 1, 1, 1);
        }
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->zone, (VEC3 *)&g_pActivePlayer->matrix.row[3])) {
            return;
        }
        for (i = 0; i < 12; i++) {
            Moby *moby = GetSpawned(params->spawner, i);

            if (moby != 0 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->zone, (VEC3 *)&moby->matrix.row[3])) {
                break;
            }
        }
        self->time = 0.0f;
        self->mode = 2;
        break;
    }
    case 2: {
        unsigned int i = 0;
        MATRIX43 *local = &state->riderLocal;
        MATRIX3 turn;
        Moby *rider;

        TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(params->keepOut, &g_pActivePlayer->matrix.row[3].x,
            &g_pActivePlayer->matrix.row[3].z);
        for (; i < 12; i++) {
            Moby *moby = GetSpawned(params->spawner, i);

            if (moby != 0 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->keepOut, (VEC3 *)&moby->matrix.row[3])) {
                TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(params->keepOut, &moby->matrix.row[3].x,
                    &moby->matrix.row[3].z);
                NotifyMoved(moby);
            }
        }
        state->angle += state->speed;
        if (state->angle >= 3.14159265f || state->angle <= -3.14159265f) {
            state->flipped ^= 1;
            if (state->flipped) {
                VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&turn, (VEC3 *)&self->matrix.row[2], 3.14159265f);
                VEC_MultiplyMatrix3__FP7MATRIX4PC7MATRIX3PC7MATRIX4(&self->matrix, &turn, &state->start);
            } else {
                CopyMatrix(&self->matrix, &state->start);
            }
            self->mode = 0;
            PickFlip(state);
        } else {
            VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&turn, (VEC3 *)&self->matrix.row[2], state->speed);
            VEC_MultiplyMatrix3__FP7MATRIX4PC7MATRIX3PC7MATRIX4(&self->matrix, &turn, &self->matrix);
        }
        rider = params->rider;
        MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(&rider->matrix, local, &self->matrix);
        NotifyMoved(rider);
        break;
    }
    }
}
