/* ThrowTie_UpdateIdealDir__FP4Moby -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Points the tie's ideal direction at its target: a fixed spot in front of the
 * player when it returns to him, else the target's aim position.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct PLAYER {
    VEC3 right;       /* 0x000 */
    float unk_0C;
    VEC3 forward;     /* 0x010 */
    float unk_1C;
    VEC3 up;          /* 0x020 */
    float unk_2C;
    VEC3 pos;         /* 0x030 */
    char pad_3C[0x224];
    Moby *moby;       /* 0x260 */
} PLAYER;

typedef struct ThrowTieState {
    PLAYER *player; /* 0x000 */
    char pad_004[0x118];
    VEC3 idealDir;  /* 0x11C */
    char pad_128[0x30];
    Moby *target;   /* 0x158 */
} ThrowTieState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;             /* 0x30 */
    char pad_3C[0x1C];
    ThrowTieState *state; /* 0x58 */
};

extern VEC3 D_L01_002AE358;

extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern float sqrtf(float x);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = LengthSquared(v);

    if (!(lengthSq < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void ThrowTie_UpdateIdealDir__FP4Moby(Moby *self)
{
    ThrowTieState *state = self->state;
    PLAYER *player = state->player;
    VEC3 pos;

    if (state->target != 0) {
        if (state->target == player->moby) {
            AddScaled(&pos, &player->pos, &player->right, D_L01_002AE358.x);
            AddScaled(&pos, &pos, &player->forward, D_L01_002AE358.y);
            AddScaled(&pos, &pos, &player->up, D_L01_002AE358.z);
        } else {
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->target, &pos, 0, 1);
        }
        Subtract(&state->idealDir, &pos, &self->pos);
        Normalize(&state->idealDir);
    }
}
