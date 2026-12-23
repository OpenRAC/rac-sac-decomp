/* WeaponPickup_DrawEffect__FP4Moby -- 600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns and draws the two pulsing glow cards of a weapon pickup.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct PickupDef {
    unsigned int gadget;        /* 0x00 */
    float height;               /* 0x04 */
    char pad_08[8];
    int helpId;                 /* 0x10 */
    const char *helpText;       /* 0x14 */
    unsigned char helpFlag;     /* 0x18 */
} PickupDef;                    /* 0x1C */

typedef struct PickupGlow {
    float angle;                /* 0x00 */
    float angleSpeed;           /* 0x04 */
    float phase;                /* 0x08 */
    float phaseSpeed;           /* 0x0C */
    float size;                 /* 0x10 */
    float sizeRange;            /* 0x14 */
    int unk_18;                 /* 0x18 */
} PickupGlow;                   /* 0x1C */

typedef struct WeaponPickupState {
    char pad_00[0x40];
    PickupGlow glow[2];         /* 0x40 */
    char pad_78[0xC];
    unsigned char kind;         /* 0x84 */
} WeaponPickupState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    WeaponPickupState *state;   /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int g_ParticleTextureHandles[];
extern const PickupDef D_L01_002AE628[];
extern unsigned int D_L01_002AE840[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, int depth);
extern float sinf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ float AddAngle(float angle, float step)
{
    float sum = angle + step;

    if (sum > 3.14159274f) {
        sum -= 6.28318548f;
    } else if (sum < -3.14159274f) {
        sum += 6.28318548f;
    }
    return sum;
}

static __inline__ void UpdateGlow(PickupGlow *glow)
{
    glow->angle = AddAngle(glow->angle, glow->angleSpeed);
    glow->phase = AddAngle(glow->phase, glow->phaseSpeed);
}

static __inline__ void DrawGlow(const VEC3 *pos, PickupGlow *glow, unsigned int color, int depth)
{
    unsigned int material;
    float size;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[288], 0, 1, 1, 1, 0, 3, 10, 0);
    size = glow->size + glow->sizeRange * sinf(glow->phase);
    DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(pos, material, size, size, color, glow->angle, depth);
}

void WeaponPickup_DrawEffect__FP4Moby(Moby *self)
{
    WeaponPickupState *state = self->state;
    const PickupDef *def = &D_L01_002AE628[state->kind];
    VEC3 pos;
    float distance;
    int i;

    Copy(&pos, &self->pos);
    pos.y += def->height;
    distance = DistanceSquared(&self->pos, &g_pActivePlayer->pos);
    for (i = 0; i < 2; i++) {
        int depth = distance > 49.0f ? 0 : -500;

        UpdateGlow(&state->glow[i]);
        DrawGlow(&pos, &state->glow[i], D_L01_002AE840[i], depth);
    }
}
