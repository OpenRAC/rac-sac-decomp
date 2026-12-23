/* CanActivate__13Piggy_Explode -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the pig may blow up: when it already does, when it was told to,
 * or when an enemy is within reach.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct PiggyData {
    char pad_00[0x64];
    int unk_64;                     /* 0x64 */
    Moby *target;                   /* 0x68 */
    int size;                       /* 0x6C */
    unsigned char scripted;         /* 0x70 */
} PiggyData;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    PiggyData *data;                /* 0x58 */
};

typedef struct StateMachine {
    int unk_00;
    const struct Piggy_Explode *active;   /* 0x04 */
    char pad_08[8];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Piggy_Explode {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Piggy_Explode;

extern float D_L03_002D7930[];
extern float D_L03_002D7950[];

extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern Moby *MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(const VEC3 *center, float radius, int include, int exclude, int form, int category, unsigned int flags);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return x * x + y * y + z * z;
}

static __inline__ int IsWithin(const VEC3 *a, const VEC3 *b, float radius)
{
    return DistanceSquared(a, b) <= radius * radius;
}

int CanActivate__13Piggy_Explode(const Piggy_Explode *self)
{
    Moby *moby = self->machine->moby;
    PiggyData *data = moby->data;

    if (self->machine->active == self) {
        return 1;
    }
    if (data->size == 0 || (data->scripted && data->unk_64 != 0)) {
        return 0;
    }
    if (moby->mode == 2) {
        return 1;
    }
    if (GADGET_IsModInstalled__FUiUi(8, 0x13)) {
        return 0;
    }
    if (data->target != 0) {
        return IsWithin(&data->target->pos, &moby->pos, D_L03_002D7930[data->size]);
    }
    return MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(&moby->pos, D_L03_002D7950[data->size], 0xC29, 0x801, 2, 0, 0) != 0;
}
