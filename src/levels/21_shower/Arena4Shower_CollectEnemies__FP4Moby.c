/* Arena4Shower_CollectEnemies__FP4Moby -- 1960 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Catches every enemy of the wave that stands in the shower's stream, hurts the
 * player when he stands in it, and breaks the objects of a list it reaches.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
};

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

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

typedef struct ShowerParams {
    Moby *drain;                    /* 0x00 */
    Spawner *spawner;               /* 0x04 */
} ShowerParams;

typedef struct ShowerState {
    char pad_00[0x18];
    Moby *caught[12];               /* 0x18 */
    unsigned int caughtCount;       /* 0x48 */
} ShowerState;

typedef struct CaughtAnim {
    unsigned int typeId;            /* 0x00 */
    unsigned int anim;              /* 0x04 */
} CaughtAnim;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern CaughtAnim D_L21_002CC500[5];
extern Moby *D_L21_0028D2DC;
extern Moby *D_L21_0028D2E0;

extern float sqrtf(float x);
extern int Arena4Drain_IsMobyCaught__FP4MobyT0(Moby *drain, Moby *moby);
extern int ArenaAmoeboidSmall_Active__FP4Moby(Moby *moby);
extern void Arena4_EnemyFlingTowel__FP4Moby(Moby *moby);
extern void Arena4_EnemyFlingSudz__FP4Moby(Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
                                               float start);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(
    Moby *moby, float amount, int type, int strength, const VEC3 *pos, const VEC3 *direction,
    Moby *attacker);
extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
    PLAYER *player, float amount, int type, int strength, const void *pos, const void *direction,
    Moby *attacker, int flag);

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

static __inline__ void AddScaled(VEC3 *v, const VEC3 *a, float s)
{
    v->x += a->x * s;
    v->y += a->y * s;
    v->z += a->z * s;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ float Normalize(VEC3 *v)
{
    float length = Length(v);

    Scale(v, 1.0f / length);
    return length;
}

/* Point of the line through origin that is nearest to origin + offset. */
static __inline__ void ProjectOnLine(VEC3 *out, const VEC3 *origin, const VEC3 *direction,
                                     const VEC3 *offset)
{
    float t = Dot(direction, offset) / Dot(direction, direction);

    out->x = t * direction->x + origin->x;
    out->y = t * direction->y + origin->y;
    out->z = t * direction->z + origin->z;
}

void Arena4Shower_CollectEnemies__FP4Moby(Moby *self)
{
    ShowerParams *params = self->params;
    ShowerState *state = self->state;
    VEC3 direction;
    VEC3 origin;
    VEC3 offset;
    VEC3 nearest;
    VEC3 push;
    VEC3 playerPush;
    float distanceSq;
    float distance;
    Moby *target;
    int i;

    Copy(&origin, &self->pos);
    AddScaled(&origin, &self->up, -3.65f);
    Copy(&direction, &self->up);

    for (i = 0; i < 12; i++) {
        Moby *moby = params->spawner->state->slots[i].moby;

        if (moby != 0 && (moby->flags & 0xE) == 0) {
            int caught = Arena4Drain_IsMobyCaught__FP4MobyT0(params->drain, state->caught[i]);
            unsigned int j;

            for (j = 0; j < state->caughtCount; j++) {
                if (moby == state->caught[j])
                    caught = 1;
            }
            if (!caught) {
                Subtract(&offset, &moby->pos, &origin);
                distanceSq = Dot(&offset, &offset);
                ProjectOnLine(&nearest, &origin, &direction, &offset);
                nearest.y += 0.001f;
                Subtract(&push, &nearest, &moby->pos);
                distance = Normalize(&push);
                if (distanceSq < 702.0f && distance < 1.75f) {
                    if (moby->type->id == 0xE58DCD01) {
                        MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(
                            moby, 0.0f, 8, 4, &origin, &direction, self);
                    } else if (moby->type->id != 0xF1B2B8B2 || ArenaAmoeboidSmall_Active__FP4Moby(moby)) {
                        unsigned int k;

                        state->caught[state->caughtCount] = moby;
                        state->caughtCount++;
                        moby->flags |= 0x10;
                        params->spawner->state->slots[i].flags |= 8;
                        for (k = 0; k < 5; k++) {
                            if (D_L21_002CC500[k].typeId == moby->type->id) {
                                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, D_L21_002CC500[k].anim, 0.125f, 0,
                                                                   1, 0.0f);
                            }
                        }
                        Arena4_EnemyFlingTowel__FP4Moby(moby);
                        Arena4_EnemyFlingSudz__FP4Moby(moby);
                    }
                }
            }
        }
    }

    {
        Moby *moby = g_pActivePlayer.player->moby;

        Subtract(&offset, &moby->pos, &origin);
        distanceSq = Dot(&offset, &offset);
        ProjectOnLine(&nearest, &origin, &direction, &offset);
        nearest.y += 0.001f;
        Subtract(&playerPush, &nearest, &moby->pos);
        distance = Normalize(&playerPush);
        if (distanceSq < 702.0f && distance < 1.75f) {
            PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
                g_pActivePlayer.player, 0.0f, 8, 4, &self->pos, &self->up, self, 0);
            Arena4_EnemyFlingSudz__FP4Moby(g_pActivePlayer.player->moby);
        }
    }

    for (target = D_L21_0028D2DC; target != D_L21_0028D2E0; target++) {
        if (target->flags & 1) {
            VEC3 offset;
            VEC3 nearest;
            VEC3 push;

            Subtract(&offset, &target->pos, &origin);
            distanceSq = Dot(&offset, &offset);
            ProjectOnLine(&nearest, &origin, &direction, &offset);
            nearest.y += 0.001f;
            Subtract(&push, &nearest, &target->pos);
            distance = Normalize(&push);
            if (distanceSq < 702.0f && distance < 1.75f) {
                MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(
                    target, 1e30f, 10, 4, &target->pos, &offset, 0);
            }
        }
    }
}
