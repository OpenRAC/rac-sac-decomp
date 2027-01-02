/* StickyBomb_Update__FP4Mobyf -- 684 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a sticky bomb: flashes it, blows it up when its time is over, and while
 * it flies moves it, sticks it to an enemy it touches or explodes on the floor.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct MobyVtbl {
    char pad_00[0x60];
    int (*canBeTargeted)(Moby *moby); /* 0x60 */
} MobyVtbl;

typedef struct MobyType {
    char pad_00[0x10];
    MobyVtbl *vtbl;    /* 0x10 */
    char pad_14[0x1C];
    unsigned int hash; /* 0x30 */
} MobyType;

struct Moby {
    char pad_00[0x20];
    VEC3 up;            /* 0x20 */
    char pad_2C[4];
    VEC3 pos;           /* 0x30 */
    char pad_3C[4];
    MobyType *type;     /* 0x40 */
    char pad_44;
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    void *state;        /* 0x58 */
    char pad_5C[0x14];
    float timer;        /* 0x70 */
};

typedef struct StickyBombState StickyBombState;

typedef struct StickyBombVtbl {
    char pad_00[0x18];
    short stickDelta; /* 0x18 */
    short stickIndex; /* 0x1A */
    int (*stick)(void *self, Moby *target); /* 0x1C */
} StickyBombVtbl;

struct StickyBombState {
    char pad_00[8];
    StickyBombVtbl *vtbl; /* 0x08 */
    char pad_0C[4];
    VEC3 velocity;        /* 0x10 */
    Moby *target;         /* 0x1C */
};

extern VEC3 G_ZeroVector;
extern const char D_L17_0022E640[]; /* "ht_sticky_bombs" */

extern int MobyColor_IsFlashing__FP4Moby(Moby *moby);
extern void MobyColor_Flash__FP4MobyUi15MobyFlashSpeedsb(Moby *moby, unsigned int color, int speed, int loop);
extern void StickyBomb_Explode__FP4Moby(Moby *self);
extern float sqrtf(float x);
extern Moby *MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(const VEC3 *pos, float radius, int a2, int a3, int a4, int category, unsigned int a6);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int GU_IsOnFloor__FPC4VEC3fPfbii(const VEC3 *pos, float height, float *out, int a3, int a4, int a5);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void StickyBomb_Update__FP4Mobyf(Moby *self, float dt)
{
    if (!MobyColor_IsFlashing__FP4Moby(self)) {
        if (self->timer < 4.0f)
            MobyColor_Flash__FP4MobyUi15MobyFlashSpeedsb(self, 0xFF0000FF, 1, 0);
        else
            MobyColor_Flash__FP4MobyUi15MobyFlashSpeedsb(self, 0xFF0000FF, 0, 0);
    }

    self->timer -= 1.0f / 25.0f;
    if (self->timer <= 0.0f) {
        StickyBomb_Explode__FP4Moby(self);
        return;
    }

    if (self->mode == 2) {
        float scale = Length(&self->up);
        StickyBombState *state = self->state;
        Moby *hit = MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(&self->pos, scale * 0.25f, 0x29, 1, 0x8002, 1, 0);

        if (hit != 0 && hit != state->target) {
            if (hit->type->vtbl->canBeTargeted != 0 && hit->type->vtbl->canBeTargeted(hit)) {
                if (hit->type->hash == 0x85FDADD9 || hit->type->hash == 0x8C087747)
                    HUDHELP_showHelp__FPCciUibT3(D_L17_0022E640, -0x93, 0xFFFFFFFF, 1, 0);
                state->vtbl->stick((char *)state + state->vtbl->stickDelta, hit);
                state->target = hit;
                self->mode = 3;
            }
        } else {
            unsigned char onFloor;

            Add(&self->pos, &state->velocity);
            onFloor = GU_IsOnFloor__FPC4VEC3fPfbii(&self->pos, 0.1f, 0, 1, 0x38, 0);
            if (onFloor) {
                Copy(&state->velocity, &G_ZeroVector);
                state->target = 0;
                StickyBomb_Explode__FP4Moby(self);
            } else {
                state->velocity.y -= 9.8f * (1.0f / 50.0f) * (1.0f / 50.0f);
            }
        }
    }
}
