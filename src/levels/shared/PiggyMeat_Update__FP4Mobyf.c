/* PiggyMeat_Update__FP4Mobyf -- 792 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs a piece of meat: it falls to the ground and waits there to be eaten; once eaten its
 * glow flies along a curve to the player and leaves a trail of flames.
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
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x224];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x10];
    float health;                   /* 0x274 */
    float maxHealth;                /* 0x278 */
    char pad_27C[0x20];
    float height;                   /* 0x29C */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_ZeroVector;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void *SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(unsigned int system, const VEC3 *pos,
    const VEC3 *velocity, float drag, float size, unsigned int color, unsigned int colorEnd, float life, float spin,
    float sizeEnd, void *matrix, int blend, unsigned int flags);
extern void PiggyMeat_Flying__FP4Moby(Moby *self);
extern int PiggyMeat_PlayerCanEatMeat__FP4MobyP6PLAYER(Moby *self, PLAYER *player);
extern void PiggyMeat_EatMeat__FP4MobyP6PLAYER(Moby *self, PLAYER *player);
extern void PiggyMeat_DrawEffects__FP4Moby(Moby *self);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

/* Offset of a point from the position of an object. */
static __inline__ void ToLocal(VEC3 *out, const VEC3 *point, const Moby *moby)
{
    out->x = point->x - moby->pos.x;
    out->y = point->y - moby->pos.y;
    out->z = point->z - moby->pos.z;
}

/* Point of a quadratic curve through three control points. */
static __inline__ void Curve(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *c, float t)
{
    float s = 1.0f - t;

    out->x = a->x * (s * s) + b->x * 2.0f * s * t + c->x * (t * t);
    out->y = a->y * (s * s) + b->y * 2.0f * s * t + c->y * (t * t);
    out->z = a->z * (s * s) + b->z * 2.0f * s * t + c->z * (t * t);
}

void PiggyMeat_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    PiggyMeatState *state = self->state;
    PLAYER *player = g_pActivePlayer;

    if (!state->landed) {
        PiggyMeat_Flying__FP4Moby(self);
    }
    if (self->mode == 1) {
        float t = 1.0f - self->timer / 90.0f;
        Glow *glow;

        self->timer -= 1.0f;
        if (self->timer < 0.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        glow = state->glow;
        if (glow != 0) {
            VEC3 middle;
            VEC3 end;
            VEC3 pos;

            Sub(&middle, &self->pos, &glow->link.start);
            Scale(&middle, 0.5f);
            Add(&middle, &glow->link.start);
            Add(&middle, &glow->link.velocity);
            Copy(&end, &g_pActivePlayer->pos);
            end.y += g_pActivePlayer->height;
            Curve(&pos, &glow->link.start, &middle, &end, t);
            ToLocal(&glow->link.offset, &pos, self);
            Copy(&state->glow->pos, &pos);
            SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(1, &state->glow->pos, &G_ZeroVector,
                0.0f, 0.05f, 0xFFAABBFF, 0x5080BBFF, 1.0f, 0.0f, 0.05f, 0, 3, 0x108);
        }
    } else {
        self->timer -= 1.0f;
        if (self->timer < 0.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        if (PiggyMeat_PlayerCanEatMeat__FP4MobyP6PLAYER(self, player)) {
            PiggyMeat_EatMeat__FP4MobyP6PLAYER(self, player);
        } else {
            PiggyMeat_DrawEffects__FP4Moby(self);
        }
    }
}
