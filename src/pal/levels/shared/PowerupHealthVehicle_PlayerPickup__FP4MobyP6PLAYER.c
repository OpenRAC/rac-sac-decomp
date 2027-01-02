/* PowerupHealthVehicle_PlayerPickup__FP4MobyP6PLAYER -- 816 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ends the flight of a health pickup at the player: the flames circle the player at
 * random angles and speeds, a glow is spawned around him and the sound is played.
 */

typedef struct { float x, y, z; } VEC3;

/* Health pickups: the five flame particles that fly to the player. */
typedef struct FlameLink {
    VEC3 offset;                            /* 0x00 */
    struct Moby *target;                    /* 0x0C */
    int w10;
    float sine;                             /* 0x14 */
    float cosine;                           /* 0x18 */
    int w1C;
    VEC3 velocity;                          /* 0x20 */
    int w2C;
    VEC3 start;                             /* 0x30 */
} FlameLink;

typedef struct Flame {
    int w00, w04;
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
    float size;                             /* 0x18 */
    float sine;                             /* 0x1C */
    float cosine;                           /* 0x20 */
    FlameLink link;                         /* 0x24 */
} Flame;

typedef struct PowerupData {
    Flame *flames[5];                       /* 0x00 */
    char pad_14[0x34];
    float framesToPlayer;                   /* 0x48 */
    float framesOfPickup;                   /* 0x4C */
} PowerupData;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x224];
    struct Moby *moby;                      /* 0x260 */
    char pad_264[0x38];
    float height;                           /* 0x29C */
} PLAYER;

typedef struct PowerupContent { PLAYER *player; } PowerupContent;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char state;                    /* 0x45 */
    char pad_46[0xE];
    PowerupData *data;                      /* 0x54 */
    PowerupContent *content;                /* 0x58 */
} Moby;

typedef struct SOUND_ASSET_HANDLE { unsigned int bank, id; } SOUND_ASSET_HANDLE;

/* Glow attached to an object. */
typedef struct GlowLink {
    VEC3 offset;                            /* 0x00 */
    char pad_0C[0x20];
    float unk_2C;                           /* 0x2C */
    char pad_30[0xC];
    float unk_3C;                           /* 0x3C */
} GlowLink;

typedef struct Glow {
    char pad_00[0x24];
    GlowLink link;                          /* 0x24 */
} Glow;

extern const VEC3 G_ZeroVector;
extern SOUND_ASSET_HANDLE g_globalSoundHandle[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Glow *MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(int system, float life, float fade,
    unsigned int color, Moby *moby, const VEC3 *offset, int joint, unsigned int flags, float size, int blend, int b);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *handle,
    float volume, float pitch, int b, float distance, unsigned char c, int d);

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *list, int index)
{
    return &list[index];
}

static __inline__ float Random(float range)
{
    return (float)rand() * 4.65661287e-10f * range;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

static __inline__ void SetRandomAngle(Flame *flame, float angle, float range)
{
    SinCos(Random(range) + angle, &flame->sine, &flame->cosine);
}

/* Lets one flame circle the player: it starts at a random angle and turns at a random
 * speed in a random direction. */
static __inline__ void StartOrbit(PowerupData *data, unsigned int index, PLAYER *player, float angle, float angleRange,
    float spin, float spinRange, float size)
{
    Flame *flame = data->flames[index];

    if (flame != 0) {
        FlameLink *link = &flame->link;

        flame->size = size;
        SetRandomAngle(data->flames[index], angle, angleRange);
        SinCos((Random(spinRange) + spin) * ((float)RandomInt(2) * 2.0f + -1.0f), &link->sine, &link->cosine);
        data->flames[index]->color = 0x80FF8080;
        link->target = player->moby;
        link->offset.z = 0.0f;
        link->offset.x = 0.0f;
        link->offset.y = player->height;
    }
}

void PowerupHealthVehicle_PlayerPickup__FP4MobyP6PLAYER(Moby *self, PLAYER *player)
{
    PowerupData *data = self->data;
    Glow *glow;
    unsigned int i;

    for (i = 0; i < 5; i++) {
        StartOrbit(data, i, player, -3.14159274f, 6.28318548f, 0.01f, 0.09f, 1.5f);
    }
    glow = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(0, 0.2f, 0.1f, 0xFFFF8080, player->moby,
        &G_ZeroVector, -1, 0x108, 5.0f, 3, 1);
    if (glow != 0) {
        GlowLink *link = &glow->link;

        link->offset.y = player->height;
        link->unk_2C = 0.15f;
        link->unk_3C = 51.0f;
    }
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(player->moby, GetSound(g_globalSoundHandle, 2), 1.0f, 1.0f, 1, 1.0f,
        0, 0);
    self->state = 5;
    data->framesOfPickup = 0.6f * 50.0f;
}
