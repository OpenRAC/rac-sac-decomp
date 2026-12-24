/* PiggyMeat_PlayerCanEatMeat__FP4MobyP6PLAYER -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player may eat a piece of meat: always in the eating round of the
 * arena, else only when he needs health and stands close to it.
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

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern int G_levelId;
extern int Arena2Controller_OnEatMeatRound__Fv(void);
extern int PLAYER_CanHeal__FP6PLAYER(PLAYER *player);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;

    return dx * dx + dy * dy + dz * dz;
}

int PiggyMeat_PlayerCanEatMeat__FP4MobyP6PLAYER(Moby *self, PLAYER *player)
{
    if (G_levelId == 9 && Arena2Controller_OnEatMeatRound__Fv()) {
        return 1;
    }
    if (!PLAYER_CanHeal__FP6PLAYER(player)) {
        return 0;
    }
    return DistanceSquared(&self->pos, &player->pos) < 1.2f * 1.2f;
}
