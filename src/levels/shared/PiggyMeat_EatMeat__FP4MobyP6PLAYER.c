/* PiggyMeat_EatMeat__FP4MobyP6PLAYER -- 908 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the player eat a piece of meat: spawns the glow that flies from it towards the player, turned
 * aside by 45 degrees, plays the sound, gives the player the health of this kind of meat, up to the
 * maximum, and counts the meal.
 *
 * Redundant in the retail code: a random direction is made and stored on the stack, and nothing
 * reads it.
 *
 * Without effect: the velocity of the glow is scaled by 1, and the compiler removes a multiplication
 * by 1 together with its loads and stores. It only shows in the address of the velocity, which is
 * kept in a saved register over the call that writes it although nothing uses it afterwards.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

/* The glowing particle that leads the eaten meat to the player. */
typedef struct GlowLink {
    VEC3 offset;                    /* 0x00 */
    char pad_0C[0x14];
    VEC3 velocity;                  /* 0x20 */
    char pad_2C[4];
    VEC3 start;                     /* 0x30 */
} GlowLink;

typedef struct Glow {
    char pad_00[0xC];
    VEC3 pos;                       /* 0x0C */
    char pad_18[0xC];
    GlowLink link;                  /* 0x24 */
} Glow;

typedef struct AttentionGetter_Flare {
    char pad_00[0x30];
} AttentionGetter_Flare;

typedef struct PiggyMeatState {
    AttentionGetter_Flare flare;    /* 0x00 */
    int type;                       /* 0x30 */
    VEC3 velocity;                  /* 0x34 */
    float gravity;                  /* 0x40 */
    float floorHeight;              /* 0x44 */
    unsigned char landed;           /* 0x48 */
    char pad_49[3];
    Glow *glow;                     /* 0x4C */
} PiggyMeatState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    PiggyMeatState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int unk_00;            /* 0x00 */
    unsigned int unk_04;            /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x224];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x10];
    float health;                   /* 0x274 */
    float maxHealth;                /* 0x278 */
} PLAYER;

typedef struct PlayerRef {
    PLAYER *player;
} PlayerRef;

extern PlayerRef g_pActivePlayer;
extern const VEC3 G_UpVector;
extern const VEC3 G_ZeroVector;
extern SOUND_ASSET_HANDLE g_globalSoundHandle[];
extern const unsigned int D_L03_002D7820[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Glow *MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(int system, float size, float grow, unsigned int color, Moby *moby, const VEC3 *offset, int joint, unsigned int texture, float spin, int blend, int flag);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *axis, VEC3 *v, float angle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float range, unsigned char channel, int flag);
extern int Arena_IncrementAmountOfBaconedUpSausageAndButteredUpBaconRatchetHasFattenedHisAssWithThisRound__Fv(void);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Direction(VEC3 *out, const VEC3 *from, const VEC3 *to)
{
    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
}

/* Returns the sine of an angle between -pi and pi and stores its cosine. */
static __inline__ float SineCosine(float angle, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *cosine = c;
    return s;
}

/* A random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float c;
    float s;
    float t;

    out->z = rand() * 9.31322575e-10f - 1.0f;
    angle = rand() * 2.92583624e-09f - 3.14159274f;
    s = SineCosine(angle, &c);
    t = Sqrt(1.0f - out->z * out->z);
    out->x = c * t;
    out->y = s * t;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *list, int index)
{
    return &list[index];
}

void PiggyMeat_EatMeat__FP4MobyP6PLAYER(Moby *self, PLAYER *player)
{
    PiggyMeatState *state = self->state;
    VEC3 random;
    Glow *glow;
    float health;

    RandomDirection(&random);
    self->mode = 1;
    glow = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(0, 0.25f, 0.2f, 0xFFFFFFFF, self, &G_ZeroVector, -1, 0x7E, 0.0f, 3, 1);
    state->glow = glow;
    if (glow != 0) {
        GlowLink *link = &glow->link;
        VEC3 toPlayer;

        Copy(&link->start, &glow->pos);
        Direction(&toPlayer, &state->glow->pos, &g_pActivePlayer.player->pos);
        Normalize(&toPlayer);
        VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&link->velocity, &G_UpVector, &toPlayer, 0.7853981853f);
        Scale(&link->velocity, 1.0f);
    }
    self->timer = 90.0f;
    self->flags |= 0x20;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(player->moby, GetSound(g_globalSoundHandle, 2), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    health = player->health + D_L03_002D7820[state->type];
    player->health = *Min(&health, &player->maxHealth);
    Arena_IncrementAmountOfBaconedUpSausageAndButteredUpBaconRatchetHasFattenedHisAssWithThisRound__Fv();
}
