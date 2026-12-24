/* Arena1Fan_CollectEnemies__FP4Moby -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the live enemies near the fan into its list and marks their spawner
 * slots as caught. The direction to each enemy is normalized but only its
 * length is used.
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

struct Moby;

/* One enemy slot of a spawner. */
typedef struct EnemySlot {
    struct Moby *enemy;             /* 0x00 */
    char pad_04[0x16];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemySlot;

typedef struct FanParams {
    char pad_00[4];
    struct Moby *spawner;           /* 0x04 */
} FanParams;

typedef struct FanState {
    char pad_000[0x32C];
    struct Moby *enemies[12];       /* 0x32C */
    int enemyCount;                 /* 0x35C */
} FanState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern float sqrtf(float x);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Forms the vector of the given length that points from b to a, and returns their distance. */
static __inline__ float GetDirection(VEC3 *out, const VEC3 *a, const VEC3 *b, float length)
{
    float distance;
    float scale;

    Subtract(out, a, b);
    distance = sqrtf(out->x * out->x + out->y * out->y + out->z * out->z);
    scale = length / distance;
    out->x = scale * out->x;
    out->y = scale * out->y;
    out->z = scale * out->z;
    return distance;
}

static __inline__ EnemySlot *Slot(Moby *spawner, int index)
{
    return &((EnemySlot *)spawner->state)[index];
}

static __inline__ Moby **At(Moby **list, int index)
{
    return &list[index];
}

void Arena1Fan_CollectEnemies__FP4Moby(Moby *self)
{
    FanParams *params = self->params;
    FanState *state = self->state;
    float length = 1.0f;
    float range = 10.0f;
    int i;

    for (i = 0; i < 12; i++) {
        Moby *enemy = Slot(params->spawner, i)->enemy;

        if (enemy != 0 && (enemy->flags & 0xE) == 0) {
            VEC3 delta;

            if (state->enemyCount == 12) {
                return;
            }
            if (!(GetDirection(&delta, (const VEC3 *)&self->matrix.row[3], (const VEC3 *)&enemy->matrix.row[3], length)
                > range)) {
                *At(state->enemies, state->enemyCount) = enemy;
                state->enemyCount++;
                Slot(params->spawner, i)->flags |= 8;
                Slot(params->spawner, i)->flags |= 4;
            }
        }
    }
}
