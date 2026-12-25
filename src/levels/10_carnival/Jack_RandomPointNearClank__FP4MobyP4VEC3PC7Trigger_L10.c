/* Jack_RandomPointNearClank__FP4MobyP4VEC3PC7Trigger -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point within two units of the player, moved ahead by the player's speed,
 * and brings it inside the trigger that holds the player, or inside the given one when the
 * player is in none.
 * The scale of the move ahead has a zero added to it, the coordinates are stored again after
 * each step, and the result of the final clamping call is not used.
 */

typedef struct VEC3 {
    float x;                                    /* 0x0 */
    float y;                                    /* 0x4 */
    float z;                                    /* 0x8 */
} VEC3;

typedef struct Trigger Trigger;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 forward;                               /* 0x020 */
    char pad_02C[0x4];
    VEC3 pos;                                   /* 0x030 */
    char pad_03C[0x12C];
    float speed;                                /* 0x168 */
} PLAYER;

/* An object that lists triggers. */
typedef struct TriggerList {
    char pad_00[0x45];
    unsigned char count;                        /* 0x45 */
    char pad_46[0xE];
    Trigger **triggers;                         /* 0x54 */
} TriggerList;

typedef struct JackParams {
    char pad_00[0x34];
    TriggerList *list;                          /* 0x34 */
} JackParams;

typedef struct Moby {
    char pad_00[0x54];
    JackParams *params;                         /* 0x54 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern int rand(void);
extern float sqrtf(float x);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern int TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(const Trigger *trigger, VEC3 *point);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ float Lerp(float from, float to, float t)
{
    return from + (to - from) * t;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ Trigger **At(const TriggerList *list, unsigned int index)
{
    return &list->triggers[index];
}

void Jack_RandomPointNearClank__FP4MobyP4VEC3PC7Trigger(Moby *self, VEC3 *out, const Trigger *trigger)
{
    PLAYER *player = g_pActivePlayer;
    JackParams *params = self->params;
    const Trigger *area;
    float reach;
    unsigned int i;
    unsigned int count;

    out->z = RandomRange(-2.0f, 2.0f);
    reach = sqrtf(4.0f - out->z * out->z);
    area = trigger;
    i = 0;
    out->x = RandomRange(-reach, reach);
    out->y = 0.0f;
    Add(out, out, &player->pos);
    AddScaled(out, out, &player->forward, Lerp(0.0f, 4.0f, player->speed / 0.08f));
    count = params->list->count;
    for (; i < count; i++) {
        const Trigger *candidate = *At(params->list, i);

        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(candidate, &player->pos)) {
            area = candidate;
            break;
        }
    }
    TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(area, out);
}
