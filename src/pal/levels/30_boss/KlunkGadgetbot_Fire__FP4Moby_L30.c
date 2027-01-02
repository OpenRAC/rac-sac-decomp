/* KlunkGadgetbot_Fire__FP4Moby -- 376 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws an acid bomb whose flight time follows from the distance to the player,
 * at one of four speeds picked at random.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 position;                  /* 0x30 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 position;                  /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);
extern int rand(void);
extern void AcidBomb_Spawn__FP4MobyP4VEC4T1f(Moby *owner, VEC4 *position, VEC4 *direction, float time);

static __inline__ float Distance(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

void KlunkGadgetbot_Fire__FP4Moby(Moby *self)
{
    float distance = Distance(&self->position, &g_pActivePlayer->position);
    float chance = RandomUnit();
    float time;

    if (chance < 0.25f)
        time = distance * 0.5f * (1.0f / 25.0f);
    else if (chance < 0.5f)
        time = distance * 0.75f * (1.0f / 25.0f);
    else if (chance < 0.75f)
        time = distance * (1.0f / 25.0f);
    else
        time = distance * 2.0f * (1.0f / 25.0f);
    AcidBomb_Spawn__FP4MobyP4VEC4T1f(self, &self->position, &self->forward, time);
}
