/* Update__14ArenaEnterYardf -- 672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs an enemy's entrance into the yard: waits a random time behind the gate,
 * lowers the gate, extends the bridge, walks out and closes everything again.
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

typedef struct AnimData {
    int anim;                   /* 0x00 */
    char pad_04[0x14];
    float speed;                /* 0x18 */
} AnimData;

typedef struct GateState {
    char pad_00[0x30];
    unsigned char gate;         /* 0x30 */
    unsigned char bridge;       /* 0x31 */
} GateState;

typedef struct GateParams {
    char pad_00[0x8];
    MATRIX4 *spawnPoint;        /* 0x08 */
} GateParams;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x14];
    GateParams *params;         /* 0x54 */
    GateState *state;           /* 0x58 */
} Moby;

typedef struct EnterYardData {
    char pad_00[0x4];
    unsigned char phase;        /* 0x04 */
    unsigned char done;         /* 0x05 */
    float timer;                /* 0x08 */
} EnterYardData;

typedef struct BehaviorContext {
    char pad_00[0xC];
    EnterYardData *data;        /* 0x0C */
    Moby *moby;                 /* 0x10 */
} BehaviorContext;

typedef struct EnterYardAnims {
    AnimData *wait;             /* 0x00 */
    AnimData *walk;             /* 0x04 */
    int pad_08[2];
    AnimData *motion;           /* 0x10 */
} EnterYardAnims;

typedef struct ArenaEnterYard {
    char pad_00[0x4];
    BehaviorContext *context;   /* 0x04 */
    char pad_08[0x8];
    EnterYardAnims *anims;      /* 0x10 */
    char pad_14[0xC];
    Moby *gate;                 /* 0x20 */
} ArenaEnterYard;

extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaEnterYard *self, const AnimData *anim, int restart, int loop, float time);
extern int rand(void);
extern void Arena3DoorBridgeCtrl_LowerGate__FP4Moby(Moby *moby);
extern void Arena3DoorBridgeCtrl_ExtendBridge__FP4Moby(Moby *moby);
extern void Arena3DoorBridgeCtrl_RaiseGate__FP4Moby(Moby *moby);
extern void Arena3DoorBridgeCtrl_RetractBridge__FP4Moby(Moby *moby);
extern void Update__13ArenaBehaviorf(ArenaEnterYard *self, float dt);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ int IsGateAt(const GateState *state, int position)
{
    return state->gate == position;
}

static __inline__ int IsBridgeAt(const GateState *state, int position)
{
    return state->bridge == position;
}

static __inline__ float RandRange(float lo, float hi)
{
    return (float)rand() * (1.0f / 2147483648.0f) * (hi - lo) + lo;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

void Update__14ArenaEnterYardf(ArenaEnterYard *self, float dt)
{
    EnterYardData *data = self->context->data;
    Moby *moby = self->context->moby;

    switch (data->phase) {
    case 0: {
        float minWait = 0.0f;
        float maxWait = 1.5f;

        CopyMatrix(&moby->matrix, self->gate->params->spawnPoint);
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims->wait, 0, 1, 0.0f);
        data->timer = RandRange(minWait, maxWait);
        data->phase = 1;
        break;
    }
    case 1:
        data->timer -= dt;
        if (data->timer <= 0.0f) {
            data->timer = 0.0f;
            Arena3DoorBridgeCtrl_LowerGate__FP4Moby(self->gate);
            data->phase = 2;
        }
        break;
    case 2:
        if (IsGateAt(self->gate->state, 2)) {
            Arena3DoorBridgeCtrl_ExtendBridge__FP4Moby(self->gate);
            data->phase = 3;
        }
        break;
    case 3:
        if (IsBridgeAt(self->gate->state, 2)) {
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims->walk, 0, 1, 0.0f);
            data->phase = 5;
        }
        break;
    case 5:
        AddScaled(&moby->matrix.row[3], &moby->matrix.row[3], &moby->matrix.row[2], self->anims->motion->speed);
        data->timer += self->anims->motion->speed;
        if (data->timer >= 9.0f) {
            Arena3DoorBridgeCtrl_RaiseGate__FP4Moby(self->gate);
            Arena3DoorBridgeCtrl_RetractBridge__FP4Moby(self->gate);
            data->done = 1;
        }
        break;
    }
    Update__13ArenaBehaviorf(self, dt);
}
