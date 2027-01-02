/* Update__18NefJumpFromChamberf -- 556 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the boss out of the chamber: it first rises by three units, then follows an
 * arc to the landing point, breaking the chamber on the way. Until the chamber
 * breaks, its timer is advanced twice in a frame. The value returned by the sound call
 * is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

struct NefariousParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    struct NefariousParams *params;         /* 0x54 */
} Moby;

typedef struct NefariousParams {
    char pad_00[0x44];
    Moby *landing;                          /* 0x44 */
    Moby *chamber;                          /* 0x48 */
} NefariousParams;

/* What the jump keeps between two frames. */
typedef struct JumpMemory {
    float progress;                         /* 0x00 */
    unsigned char jumping;                  /* 0x04 */
    unsigned char finished;                 /* 0x05 */
    char pad_06[2];
    VEC3 start;                             /* 0x08 */
    float startHeight;                      /* 0x14 */
    float time;                             /* 0x18 */
} JumpMemory;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpMemory *memory;                     /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NefJumpFromChamber {
    int f0;                                 /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NefJumpFromChamber;

#define FRAME_TIME (1.0f / 25.0f)

extern const SoundHandle D_L30_0039A9D0;
extern void PLAYER_SetInvulnerbilityTimer__Ff(float time);
extern void SpecialBreakable_Break__FP4Moby(Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, float s, const VEC3 *a)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void Update__18NefJumpFromChamberf(NefJumpFromChamber *self, float dt)
{
    JumpMemory *memory = self->machine->memory;
    Moby *moby = self->machine->moby;
    NefariousParams *params = moby->params;

    PLAYER_SetInvulnerbilityTimer__Ff(25.0f);
    if (memory->jumping) {
        VEC3 way;
        VEC3 step;
        VEC3 pos;
        float side;

        if ((memory->time += FRAME_TIME) < 0.2f && (memory->time += FRAME_TIME) >= 0.2f) {
            SpecialBreakable_Break__FP4Moby(params->chamber);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L30_0039A9D0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        memory->progress += FRAME_TIME;
        if (memory->progress > 1.0f) {
            memory->progress = 1.0f;
            memory->finished = 1;
        }
        Sub(&way, &params->landing->pos, &memory->start);
        Scale(&step, memory->progress, &way);
        Add(&pos, &memory->start, &step);
        Copy(&moby->pos, &pos);
        side = 2.0f * memory->progress - 1.0f;
        moby->pos.y += (-(side * side) + 1.0f) * 1.5f;
    } else {
        moby->pos.y += 1.5f * FRAME_TIME;
        if (moby->pos.y - memory->startHeight >= 3.0f) {
            moby->pos.y = memory->startHeight + 3.0f;
            Copy(&memory->start, &moby->pos);
            memory->jumping = 1;
        }
    }
}
