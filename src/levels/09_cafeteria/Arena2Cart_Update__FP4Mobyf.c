/* Arena2Cart_Update__FP4Mobyf -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops the cart until it lands, with a sound on impact, and keeps the knives
 * placed on it.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward; /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x8];
    unsigned char form; /* 0x44 */
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    struct CartParams *params; /* 0x54 */
    struct CartState *state; /* 0x58 */
} Moby;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct CartParams {
    MobyLink knives[8]; /* 0x00 */
    VEC3 offsets[8]; /* 0x20 */
} CartParams;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct CartState {
    char pad_00[0x20];
    float speed; /* 0x20 */
    char pad_24[4];
    int delay; /* 0x28 */
} CartState;

typedef struct {
    VEC3 normal; /* 0x00 */
    char pad_0C[4];
    Moby *moby; /* 0x10 */
    int type; /* 0x14 */
} __attribute__((aligned(16))) CollSurfaceInfo;

enum {
    CART_FALLING = 0,
    CART_WAITING = 1,
    CART_LANDED = 2
};

extern const VEC3 G_UpVector;
extern SOUND_ASSET_HANDLE D_L09_003D3758;

extern int MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
    float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float length, int category, int mask, Moby *filter);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float dist, unsigned char c, int d);
extern void Arena2Cart_Moved__FP4Moby(Moby *moby);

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

void Arena2Cart_Update__FP4Mobyf(Moby *self, float dt)
{
    CartState *state = self->state;
    CartParams *params = self->params;
    unsigned int i;

    if (self->mode == CART_WAITING) {
        if (--state->delay == 0) {
            self->mode = CART_FALLING;
        }
    }
    if (self->mode == CART_FALLING) {
        CollSurfaceInfo surface;
        float distance;

        state->speed += 0.05f;
        if (state->speed > 0.3f) {
            state->speed = 0.3f;
        }
        if (MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
                &distance, &surface, &self->pos, state->speed, 0x838, 0, self)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L09_003D3758, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            AddScaled(&self->pos, &self->pos, &G_UpVector, -distance);
            self->mode = CART_LANDED;
        } else {
            AddScaled(&self->pos, &self->pos, &self->forward, -state->speed);
        }
        Arena2Cart_Moved__FP4Moby(self);
    }
    for (i = 0; i < 8; i++) {
        Moby *knife = params->knives[i].moby;

        if (knife != 0) {
            Add(&knife->pos, &self->pos, &params->offsets[i]);
        }
    }
}
