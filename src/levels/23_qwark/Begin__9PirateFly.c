/* Begin__9PirateFly -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the pirate flying away from the player at a random speed and spin, and gives back its slot in the enemy controller.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;

typedef struct Range {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
} Range;

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerState {
    AttackSlot slots[12];           /* 0x000 */
    char pad_180[0x14];
    unsigned char numActive;        /* 0x194 */
} ControllerState;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerState *state;         /* 0x58 */
} ControllerMoby;

typedef struct PirateState {
    char pad_00[0x30];
    ControllerMoby *controller;     /* 0x30 */
    char pad_34[4];
    unsigned int slot;              /* 0x38 */
} PirateState;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    PirateState *state;             /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

typedef struct PirateFlyData {
    char pad_00[0x28];
    VEC3 velocity;                  /* 0x28 */
    float spin;                     /* 0x34 */
    float unk_38;                   /* 0x38 */
    unsigned char landed;           /* 0x3C */
} PirateFlyData;

typedef struct StateMachine {
    char pad_00[0xC];
    PirateFlyData *data;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct PirateFly {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} PirateFly;

extern ActivePlayer g_pActivePlayer;
extern Range D_L23_00244BB0;
extern Range D_L23_00244BB8;
extern Range D_L23_00244BC0;

extern int rand(void);
extern float sqrtf(float x);
extern void *memset(void *dst, int value, unsigned int size);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

static __inline__ float RandomInRange(const Range *range)
{
    float min = range->min;
    float size = range->max - min;

    return min + size * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void Subtract2D(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

/* Gives the vector a length along the ground. */
static __inline__ void SetLength2D(VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 9.5367432e-07f)) {
        scale = length / sqrtf(scale);
        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

/* Frees an attack slot. */
static __inline__ void ReleaseSlot(ControllerMoby *controller, unsigned int slot)
{
    ControllerState *state = controller->state;
    AttackSlot *entry = &state->slots[slot];

    if (entry->flags & 1) {
        state->numActive--;
    }
    memset(entry, 0, sizeof(AttackSlot));
}

void Begin__9PirateFly(PirateFly *self)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    PirateFlyData *data = machine->data;
    PirateState *state = moby->state;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xC, 0.125f, 0, 1, 0.0f);
    data->velocity.y = RandomInRange(&D_L23_00244BB0);
    Subtract2D(&data->velocity, &moby->pos, &g_pActivePlayer.player->pos);
    SetLength2D(&data->velocity, RandomInRange(&D_L23_00244BB8));
    data->spin = RandomInRange(&D_L23_00244BC0);
    data->unk_38 = 0.4f;
    data->landed = 0;
    if (state->slot != 0xFF) {
        ReleaseSlot(state->controller, state->slot);
        state->slot = 0xFF;
        moby->flags &= ~0x10;
    }
}
