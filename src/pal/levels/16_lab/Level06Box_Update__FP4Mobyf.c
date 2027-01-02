/* Level06Box_Update__FP4Mobyf -- 1616 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a hover box of the stadium level: keeps its marker between the box and the player, changes its
 * state when needed, and moves it. The box rises to its hover height, bobs around it, falls and is pushed
 * back at the edges of its area, or lies on the floor, where the help text about moving boxes is shown
 * once. The sideways speed fades out. As in the retail code, zero is added to the distance of the marker.
 *
 * The three vectors of `unused` are never read or written; the retail frame has the place for them.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Trigger Trigger;

typedef struct BoxParams {
    int unk_00;
    const Trigger *area;            /* 0x04 */
    int unk_08;
    struct Moby *marker;            /* 0x0C */
    unsigned char keepInside;       /* 0x10 */
} BoxParams;

typedef struct BoxState {
    char pad_000[0x1B8];
    VEC3 velocity;                  /* 0x1B8 */
    char pad_1C4[4];
    unsigned char size;             /* 0x1C8 */
    unsigned char sliding;          /* 0x1C9 */
    char pad_1CA[2];
    float height;                   /* 0x1CC */
} BoxState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xA];
    unsigned char phase;            /* 0x46: 0 rising, 1 hovering, 2 falling, 3 resting */
    char pad_47[0xD];
    BoxParams *params;              /* 0x54 */
    BoxState *state;                /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1F0];
    Moby *carried;                  /* 0x22C */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_ZeroVector;
extern const float D_L16_002B95F0[];
extern const float D_L16_002B9600[];
extern const float D_L16_002B9630[];
extern const float D_L16_002B9650[];
extern const char D_L16_002B4A68[];         /* "ht_box_move" */

extern float sqrtf(float x);

extern void Level06Box_SwitchState__FP4Moby(Moby *self);
extern void Level06Box_HandleRoofCollision__FP4Moby(Moby *self);
extern void Level06Box_HandleFallDamage__FP4Moby(Moby *self);
extern void Level06Box_HandleLateralCollision__FP4Moby(Moby *self);
extern void Level06Box_DrawJets__FP4Moby(Moby *self);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a, int b);
extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float FlatLengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->z * v->z;
}

static __inline__ void CopyFlat(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void NegateFlat(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->z = -in->z;
}

static __inline__ void AddFlat(VEC3 *v, const VEC3 *add)
{
    v->x += add->x;
    v->z += add->z;
}

/* Gives the horizontal part of a vector the given length. */
static __inline__ void SetFlatLength(VEC3 *v, float length)
{
    float squared = FlatLengthSquared(v);

    if (!(squared < 1.0f / 1048576.0f)) {
        squared = length / sqrtf(squared);
        v->x = squared * v->x;
        v->z = squared * v->z;
    }
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

/* What the floor takes from the speed of a sliding box in one picture. */
#define SLIDE_FRICTION (30.0f * (1.0f / 25.0f) * (1.0f / 25.0f))

void Level06Box_Update__FP4Mobyf(Moby *self, float dt)
{
    BoxParams *params = self->params;
    BoxState *state = self->state;
    VEC3 offset;
    VEC3 unused[3];

    if (params->marker != 0) {
        offset.x = g_pActivePlayer->pos.x - self->pos.x;
        offset.z = g_pActivePlayer->pos.z - self->pos.z;
        SetFlatLength(&offset, D_L16_002B95F0[state->size] + 0.0f);
        offset.y = 0.2f;
        Add(&params->marker->pos, &offset, &self->pos);
    }
    Level06Box_SwitchState__FP4Moby(self);
    switch (self->phase) {
    case 0:
        if (g_pActivePlayer->carried == self) {
            state->velocity.y = 0.0f;
        } else {
            state->velocity.y = D_L16_002B9630[state->size];
        }
        Level06Box_HandleRoofCollision__FP4Moby(self);
        if (state->height + state->velocity.y >= D_L16_002B9600[state->size]) {
            state->velocity.y = D_L16_002B9600[state->size] - state->height;
        }
        state->height += state->velocity.y;
        Level06Box_DrawJets__FP4Moby(self);
        break;
    case 1:
        if (g_pActivePlayer->carried == self) {
            state->velocity.y = 0.0f;
        } else if (state->height + state->velocity.y >= D_L16_002B9600[state->size]) {
            state->velocity.y -= D_L16_002B9650[state->size];
        } else {
            state->velocity.y += D_L16_002B9650[state->size];
        }
        Level06Box_HandleRoofCollision__FP4Moby(self);
        state->height += state->velocity.y;
        Level06Box_DrawJets__FP4Moby(self);
        break;
    case 2:
        Level06Box_HandleFallDamage__FP4Moby(self);
        if (params->keepInside && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->area, &self->pos)) {
            if (self->pos.x > 68.076f && state->velocity.x > -5.0f * (1.0f / 25.0f)) {
                state->sliding = 1;
                state->velocity.x = -5.0f * (1.0f / 25.0f);
            }
            if (self->pos.x < 34.55f && state->velocity.x < 5.0f * (1.0f / 25.0f)) {
                state->velocity.x = 5.0f * (1.0f / 25.0f);
                state->sliding = 1;
            }
            if (self->pos.z > 3.03f && state->velocity.z > -5.0f * (1.0f / 25.0f)) {
                state->velocity.z = -5.0f * (1.0f / 25.0f);
                state->sliding = 1;
            }
            if (self->pos.z < -7.165f && state->velocity.z < 5.0f * (1.0f / 25.0f)) {
                state->velocity.z = 5.0f * (1.0f / 25.0f);
                state->sliding = 1;
            }
        }
        state->velocity.y -= 12.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        break;
    case 3:
        if (!HUDHELP_WasShown__Fi(-0xAC) && state->size == 0 && GU_IsOnScreen__FPC4VEC3(&self->pos) &&
            TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->area, &self->pos) &&
            DistanceSquared(&g_pActivePlayer->pos, &self->pos) <= 25.0f) {
            do {
                HUDHELP_showHelp__FPCciUibT3(D_L16_002B4A68, -0xAC, 0xFFFFFFFF, 1, 0);
            } while (0);
        }
        break;
    }
    if (state->sliding) {
        if (FlatLengthSquared(&state->velocity) < SLIDE_FRICTION * SLIDE_FRICTION) {
            state->sliding = 0;
            CopyFlat(&state->velocity, &G_ZeroVector);
        } else {
            NegateFlat(&offset, &state->velocity);
            SetFlatLength(&offset, SLIDE_FRICTION);
            AddFlat(&state->velocity, &offset);
            Level06Box_HandleLateralCollision__FP4Moby(self);
        }
    }
    Add(&self->pos, &self->pos, &state->velocity);
    MOBY_Moved__FP4Moby(self);
}
