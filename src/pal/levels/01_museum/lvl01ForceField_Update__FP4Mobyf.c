/* lvl01ForceField_Update__FP4Mobyf -- 1040 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Scrolls the textures of the force field, hurts the player who touches it, pushing
 * to the side the player came from, and hides the field when the player is far away.
 *
 * The original code clears offset and hitPos and then overwrites their x, y and z
 * before reading them, and it adds a zero scroll speed to overlayU; both redundant
 * operations are kept as they are in the game.
 */

#define FRAME_TIME (1.0f / 50.0f)

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Trigger {
    int field_00;                   /* 0x00 */
    MATRIX4 localToWorld;           /* 0x04 */
    MATRIX4 worldToLocal;           /* 0x44 */
    char pad_84[4];
    unsigned char shape;            /* 0x88 */
} Trigger;

typedef struct ForceFieldState {
    float scrollU[2];               /* 0x00 */
    float scrollV[2];               /* 0x08 */
    float overlayU;                 /* 0x10 */
    float overlayV;                 /* 0x14 */
    Trigger trigger;                /* 0x18 */
} ForceFieldState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    ForceFieldState *state;         /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const float D_L01_002AC858[2];
extern const float D_L01_002AC860[2];

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC4 *point);
extern void *memset(void *dst, int value, unsigned int size);
extern void PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
    PLAYER *player, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir,
    Moby *moby, int flag);

static __inline__ float Wrap(float *value, float min, float max)
{
    float x = *value;

    if (x < min)
        x = *value = max - (min - x);
    else if (x > max)
        x = *value = x - max + min;
    return x;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float LengthSquared(const VEC4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

void lvl01ForceField_Update__FP4Mobyf(Moby *self, float dt)
{
    ForceFieldState *state = self->state;
    VEC4 offset;

    state->scrollU[0] += D_L01_002AC858[0];
    state->scrollV[0] += D_L01_002AC860[0];
    state->scrollU[1] += D_L01_002AC858[1];
    state->scrollV[1] += D_L01_002AC860[1];
    state->overlayU += 0.0f * FRAME_TIME;
    state->overlayV += 0.6f * FRAME_TIME;

    Wrap(&state->scrollU[0], 0.0f, 1.0f);
    Wrap(&state->scrollV[0], 0.0f, 1.0f);
    Wrap(&state->scrollU[1], 0.0f, 1.0f);
    Wrap(&state->scrollV[1], 0.0f, 1.0f);
    Wrap(&state->overlayU, 0.0f, 1.0f);
    Wrap(&state->overlayV, 0.0f, 1.0f);

    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(&state->trigger, &g_pActivePlayer->pos)) {
        VEC4 toField;
        VEC4 hitPos;

        memset(&offset, 0, sizeof(offset));
        Subtract(&toField, &state->trigger.localToWorld.pos, &g_pActivePlayer->pos);
        if (Dot(&toField, &state->trigger.localToWorld.forward) > 0.0f)
            Copy(&offset, &state->trigger.localToWorld.forward);
        else
            Negate(&offset, &state->trigger.localToWorld.forward);

        memset(&hitPos, 0, sizeof(hitPos));
        Add(&hitPos, &g_pActivePlayer->pos, &offset);
        PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
            g_pActivePlayer, 0.0f, 2, 4, &hitPos, 0, self, 0);
    }

    Subtract(&offset, &self->matrix.pos, &g_pActivePlayer->pos);
    if (LengthSquared(&offset) > 1600.0f)
        self->flags |= 0x20;
    else
        self->flags &= ~0x20;
}
