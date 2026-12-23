/* WeaponPickup_ForceDelivery__FP4Moby -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the delivery of a weapon pickup by a gadget bot facing the drop point.
 * Without a bot the pickup is placed at once.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby Moby;

typedef struct WeaponPickupState {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    char pad_30[0x58];
    Moby *bot;                  /* 0x88 */
} WeaponPickupState;

struct Moby {
    VEC4 row[3];                /* 0x00 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[5];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x11];
    WeaponPickupState *state;   /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
};

extern const VEC3 G_UpVector;
extern Moby *D_L01_0026CB8C;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char mode);
extern void GadgetBotRappel_SetPickup__FP4MobyT0(Moby *bot, Moby *pickup);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

void WeaponPickup_ForceDelivery__FP4Moby(Moby *self)
{
    WeaponPickupState *state = self->state;
    MATRIX4 matrix;

    self->timer = 0.0f;
    Copy((VEC3 *)&matrix.row[3], (VEC3 *)&self->pos);
    Copy((VEC3 *)&matrix.row[1], &G_UpVector);
    Negate((VEC3 *)&matrix.row[2], (VEC3 *)&state->forward);
    Negate((VEC3 *)&matrix.row[0], (VEC3 *)&state->right);
    matrix.row[0].w = 0.0f;
    matrix.row[1].w = 0.0f;
    matrix.row[2].w = 0.0f;
    matrix.row[3].w = 1.0f;
    state->bot = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD2F32E52, 0xD2F32E52, &matrix, 7);
    if (state->bot == 0) {
        self->mode = 2;
        self->flags &= ~0x20;
    } else {
        state->bot->pos.y += 2.0f;
        GadgetBotRappel_SetPickup__FP4MobyT0(state->bot, self);
        self->phase = 1;
        self->flags &= ~0x20;
        self->mode = 1;
        D_L01_0026CB8C = self;
    }
}
