/* PLAYER_Reset__FP6PLAYER -- 1376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the player back into its initial state: transform, springs, ability flags,
 * weapons, first person view and secondary animation.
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
    VEC4 right; /* 0x00 */
    VEC4 up;    /* 0x10 */
    VEC4 fwd;   /* 0x20 */
    VEC4 pos;   /* 0x30 */
} MATRIX4;

typedef struct MATRIX3 {
    float m[3][3];
} MATRIX3;

typedef struct SPRING_F {
    float field_00[6];
} SPRING_F;

typedef struct SPRING_V4 {
    float field_00[15];
} SPRING_V4;

typedef struct Predictor {
    int unk_00;
} Predictor;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x28];
    int flags; /* 0x64 */
} Moby;

struct PLAYER;

typedef struct GadgetState {
    void (*reset)(struct PLAYER *player); /* 0x00 */
} GadgetState;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x000 */
    char pad_040[0x6C];
    VEC4 field_0AC;      /* 0x0AC */
    SPRING_V4 field_0BC; /* 0x0BC */
    SPRING_V4 field_0F8; /* 0x0F8 */
    SPRING_F field_134;  /* 0x134 */
    SPRING_F field_14C;  /* 0x14C */
    float field_164;     /* 0x164 */
    float field_168;     /* 0x168 */
    float field_16C;     /* 0x16C */
    VEC4 field_170;      /* 0x170 */
    char pad_180[0x20];
    VEC3 field_1A0; /* 0x1A0 */
    char pad_1AC[0xC];
    float field_1B8; /* 0x1B8 */
    char pad_1BC[0x18];
    SPRING_F field_1D4;  /* 0x1D4 */
    SPRING_V4 field_1EC; /* 0x1EC */
    char pad_228[1];
    unsigned char field_229; /* 0x229 */
    char pad_22A[0x36];
    Moby *moby;             /* 0x260 */
    int abilities;          /* 0x264 */
    int field_268;          /* 0x268 */
    char pad_26C[4];
    int field_270; /* 0x270 */
    char pad_274[0x18];
    int field_28C; /* 0x28C */
    char pad_290[0xC];
    float height;       /* 0x29C */
    float heightOffset; /* 0x2A0 */
    char pad_2A4[0x24];
    VEC3 field_2C8; /* 0x2C8 */
    char pad_2D4[4];
    MATRIX3 field_2D8;   /* 0x2D8 */
    Predictor predictor; /* 0x2FC */
    char pad_300[0xBC];
    int field_3BC; /* 0x3BC */
    char pad_3C0[0x78];
    VEC4 field_438;  /* 0x438 */
    VEC4 field_448;  /* 0x448 */
    float field_458; /* 0x458 */
    char pad_45C[0x68];
    SPRING_F springs[7];     /* 0x4C4 */
    unsigned char field_56C; /* 0x56C */
    char pad_56D[7];
    GadgetState *gadgets; /* 0x574 */
    char pad_578[0x134];
    int field_6AC; /* 0x6AC */
    char pad_6B0[0xAC];
    float field_75C; /* 0x75C */
    char pad_760[0xC];
    float field_76C; /* 0x76C */
    float field_770; /* 0x770 */
    char pad_774[0x338];
    int field_AAC; /* 0xAAC */
} PLAYER;

extern const MATRIX4 g_identityMatrix;
extern const VEC4 G_ZeroVector;
extern const MATRIX3 g_identityMatrix3;
extern VEC4 G_UpVector;
extern const VEC4 D_L01_003B5E18;
extern unsigned char g_bRenderPlayerShadow;

extern void Predictor_Reset__FP9PredictorPC7MATRIX4(Predictor *predictor, const MATRIX4 *matrix);
extern void GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(SPRING_V4 *spring, VEC4 *value, float a, float b,
                                                          float c);
extern void GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(SPRING_F *spring, float value, float a, float b, float c);
extern void SECANIM_Init__FP6PLAYER(PLAYER *player);
extern void WEAPON_Init__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_InitOnce__FP6PLAYER(PLAYER *player);
extern void HEALTHUP_InitOnce__Fv(void);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->fwd.x = in->fwd.x;
    out->fwd.y = in->fwd.y;
    out->fwd.z = in->fwd.z;
    out->fwd.w = in->fwd.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

void PLAYER_Reset__FP6PLAYER(PLAYER *self)
{
    CopyMatrix(&self->matrix, &g_identityMatrix);
    if (self->moby != 0) {
        CopyVec3((VEC3 *)&self->matrix.pos, &self->moby->pos);
    }
    Predictor_Reset__FP9PredictorPC7MATRIX4(&self->predictor, &self->matrix);
    CopyVec4(&self->field_170, &self->matrix.pos);
    CopyVec4(&self->field_0AC, &G_ZeroVector);
    self->field_164 = 0.0f;
    self->field_1B8 = 30.0f;
    GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(&self->field_0F8, &self->matrix.fwd, 0.3f, 0.2f, 10000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->field_134, 0.0f, 0.1f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->field_14C, 1.0f, 0.1f, 0.2f, 100000.0f);
    self->field_168 = 0.0f;
    self->field_16C = 0.0f;
    GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(&self->field_0BC, &self->matrix.fwd, 0.3f, 0.2f, 10000.0f);
    CopyVec3(&self->field_1A0, (VEC3 *)&self->matrix.fwd);
    self->field_2D8 = g_identityMatrix3;
    SetVec3(&self->field_2C8, 0.0f, 0.0f, 0.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->field_1D4, 0.0f, 0.1f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(&self->field_1EC, &G_UpVector, 0.1f, 0.2f, 100000.0f);
    self->field_229 = 0;
    self->field_3BC = 0;
    self->field_56C = 0;
    SECANIM_Init__FP6PLAYER(self);
    self->abilities &= ~0x2;
    self->abilities |= 0x1;
    self->abilities |= 0x4;
    self->abilities |= 0x8;
    self->abilities &= ~0x10;
    self->abilities &= ~0x20;
    self->abilities &= ~0x40;
    self->abilities &= ~0x80;
    self->abilities |= 0x400;
    self->abilities &= ~0x800;
    self->abilities &= ~0x1000;
    self->abilities &= ~0x2000;
    self->abilities |= 0x8000;
    self->abilities &= ~0x4000;
    self->abilities &= ~0x20000;
    self->abilities &= ~0x40000;
    self->abilities &= ~0x100000;
    self->abilities &= ~0x1000000;
    self->abilities &= ~0x2000000;
    self->abilities |= 0x4000000;
    self->height = 0.6f;
    self->field_270 &= ~0x1;
    self->field_268 &= ~0x2;
    self->field_268 |= 0x4;
    self->abilities &= ~0x40000000;
    self->field_6AC &= ~0x20;
    self->field_75C = 0.8f;
    self->field_28C = 0;
    self->heightOffset = 0.0f;
    self->field_AAC = 0;
    WEAPON_Init__FP6PLAYER(self);
    if (self->gadgets->reset != 0) {
        self->gadgets->reset(self);
    }
    FIRSTPERSON_InitOnce__FP6PLAYER(self);
    HEALTHUP_InitOnce__Fv();
    if (self->moby != 0) {
        self->moby->flags &= ~0x8;
    }
    self->field_76C = 0.0f;
    self->field_770 = 0.0f;
    g_bRenderPlayerShadow = 1;
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[0], 0.0f, 0.4f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[1], 0.0f, 0.4f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[2], 0.0f, 0.15f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[3], 0.0f, 0.15f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[4], 0.0f, 0.5f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[5], 0.0f, 0.3f, 0.2f, 100000.0f);
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->springs[6], 0.0f, 0.4f, 0.2f, 100000.0f);
    self->field_438 = D_L01_003B5E18;
    self->field_448 = D_L01_003B5E18;
    self->field_458 = 0.0f;
}
