/* Arena4Drain_CollectEnemies__FP4Moby -- 588 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Catches the enemies of the wave that come near the drain and are not caught yet, and
 * starts their caught animation. The direction to each enemy is normalized but never
 * read, as in the retail code.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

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

typedef struct DrainParams {
    char pad_00[0x10];
    Spawner *spawner;               /* 0x10 */
} DrainParams;

typedef struct DrainState {
    char pad_00[0x10];
    Moby *caught[12];               /* 0x10 */
    unsigned int caughtCount;       /* 0x40 */
} DrainState;

typedef struct CaughtAnim {
    unsigned int typeId;            /* 0x00 */
    unsigned int anim;              /* 0x04 */
} CaughtAnim;

extern CaughtAnim D_L21_002CC398[5];

extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
                                               float start);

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

static __inline__ int IsCaught(const DrainState *state, const Moby *moby)
{
    int caught = 0;
    unsigned int i;

    for (i = 0; i < state->caughtCount; i++) {
        if (moby == state->caught[i])
            caught = 1;
    }
    return caught;
}

void Arena4Drain_CollectEnemies__FP4Moby(Moby *self)
{
    DrainParams *params = self->params;
    DrainState *state = self->state;
    VEC3 pos;
    int i;

    Copy(&pos, &self->pos);
    for (i = 0; i < 12; i++) {
        Moby *moby = params->spawner->state->slots[i].moby;

        if (moby != 0 && moby->type->id != 0xE58DCD01 && !IsCaught(state, moby)) {
            VEC3 offset;
            float distance;

            Subtract(&offset, &moby->pos, &pos);
            distance = Length(&offset);
            Scale(&offset, 1.0f / distance);
            if (distance < 1.75f) {
                unsigned int k;

                state->caught[state->caughtCount] = moby;
                state->caughtCount++;
                params->spawner->state->slots[i].flags |= 8;
                for (k = 0; k < 5; k++) {
                    if (D_L21_002CC398[k].typeId == moby->type->id) {
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, D_L21_002CC398[k].anim, 0.125f, 0, 1, 0.0f);
                    }
                }
                moby->timer = 4.0f;
            }
        }
    }
}
