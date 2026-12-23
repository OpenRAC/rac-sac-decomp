/* BeeMine_CreateSwarmManager__FP4Moby -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a bee mine its swarm: spawns a new swarm manager or, when none is
 * free, takes over the owner's swarm that is farthest from the mine. Returns
 * whether the mine has a swarm; without one it switches to its last mode.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct BeeMineState {
    struct PLAYER *player;  /* 0x00 */
    char pad_04[0x24];
    struct Moby *swarm;     /* 0x28 */
    char pad_2C[0x10];
    VEC4 direction;         /* 0x3C */
} BeeMineState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;               /* 0x30 */
    char pad_40[5];
    unsigned char mode;     /* 0x45 */
    char pad_46[0x12];
    BeeMineState *state;    /* 0x58 */
    char pad_5C[0x24];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;            /* 0x0C */
    char pad_10[0x2C];
    int count;              /* 0x3C */
} MobyType;

extern float sqrtf(float x);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern Moby *SwarmManager_Spawn__FP4MobyP4VEC4T1P6PLAYER(Moby *moby, VEC4 *pos, VEC4 *direction, struct PLAYER *player);
extern Moby *SwarmManager_Respawn__FP4MobyT0P4VEC4T2(Moby *moby, Moby *swarm, VEC4 *pos, VEC4 *direction);

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(VEC4 *out, const VEC4 *in)
{
    float length = Length(in);
    float scale = 1.0f / length;

    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ float DistanceSquared(const VEC4 *a, const VEC4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

int BeeMine_CreateSwarmManager__FP4Moby(Moby *self)
{
    BeeMineState *state = self->state;
    VEC4 direction;

    Normalize(&direction, &state->direction);
    state->swarm = SwarmManager_Spawn__FP4MobyP4VEC4T1P6PLAYER(self, &self->pos, &direction, state->player);
    if (state->swarm == 0) {
        MobyType *type = MOBY_GetType__FUi(0xA6FC50BB);

        if (type != 0) {
            Moby *end = type->mobys + type->count;
            Moby *moby;
            Moby *farthest = 0;
            float farthestDistance = 0.0f;

            for (moby = type->mobys; moby != end; moby++) {
                if (MOBY_GetOwner__FPC4Moby(moby) == state->player) {
                    float distance = DistanceSquared(&moby->pos, &self->pos);

                    if (distance > farthestDistance) {
                        farthestDistance = distance;
                        farthest = moby;
                    }
                }
            }
            if (farthest != 0) {
                state->swarm = SwarmManager_Respawn__FP4MobyT0P4VEC4T2(self, farthest, &self->pos, &direction);
            }
        }
    }
    if (state->swarm == 0) {
        self->mode = 8;
        return 0;
    }
    return 1;
}
