/* CuffLinkBomb_WaitCarrier__FP4Moby -- 1064 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps the bomb on its carrier while the fuse runs down and detonates it when
 * the time is over or another target comes close, sometimes with a remark.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Position {
    VEC3 v;
    float w;
} Position;

typedef struct Moby {
    VEC4 right;
    VEC3 up;                    /* +0x10 */
    float unk_1C;
    VEC4 fwd;                   /* +0x20 */
    Position pos;               /* +0x30 */
    char pad_40[0x18];
    void *state;                /* +0x58 */
    char pad_5C[8];
    unsigned int flags;         /* +0x64 */
    char pad_68[8];
    float timer;                /* +0x70 */
} Moby;

typedef struct CuffLinkBombConfig {
    char pad_00[0x1C];
    float radius;               /* +0x1C */
} CuffLinkBombConfig;

typedef struct CuffLinkBombState {
    char pad_00[0x34];
    Moby *carrier;              /* +0x34 */
    float scale;                /* +0x38 */
    char pad_3C[0x1C];
    QUAT targetRotation;        /* +0x58 */
    QUAT rotation;              /* +0x68 */
    float rotationSpeed;        /* +0x78 */
    int unk_7C;
    CuffLinkBombConfig *config; /* +0x80 */
    char pad_84[0x10];
    float pulse;                /* +0x94 */
    char pad_98[0x90];
    float scaleFactor;          /* +0x128 */
    MATRIX3 orientation;        /* +0x12C */
} CuffLinkBombState;

extern unsigned int D_L01_003B1D38;
extern const char D_L01_002A72B8[];
extern const char D_L01_002A72C8[];
extern const char D_L01_002A72D8[];

extern void CuffLinkBomb_Explode__FP4MobyPC4VEC3(Moby *moby, const VEC3 *pos);
extern void CuffLinkBomb_AgeUpdate__FP4Mobyff(Moby *moby, float inner, float outer);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern void Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(MATRIX3 *m, const QUAT *q);
extern void MatrixMul__FP7MATRIX3PC7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX3 *a, const MATRIX4 *b);
extern void MatrixMul__FP7MATRIX417MatrixOpScaleEnumPC7MATRIX3fff(MATRIX4 *out, int op, const MATRIX3 *m, float x, float y, float z);
extern void DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *pos, unsigned int texture, float width, float height, unsigned int color, int blend, float bias, int flag);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int rand(void);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

#define SHOW_HELP(text, id)                                                \
    do {                                                                   \
        HUDHELP_showHelp__FPCciUibT3((text), (id), 0xFFFFFFFF, 0, 0);      \
    } while (0)

static __inline__ void Vec3_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Matrix3_Copy(MATRIX3 *out, const MATRIX3 *in)
{
    Vec3_Copy(&out->row[0], &in->row[0]);
    Vec3_Copy(&out->row[1], &in->row[1]);
    Vec3_Copy(&out->row[2], &in->row[2]);
}

static __inline__ void Vec3_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ int RandomChance(float chance)
{
    return rand() * (1.0f / 2147483648.0f) <= chance;
}

void CuffLinkBomb_WaitCarrier__FP4Moby(Moby *moby)
{
    CuffLinkBombState *state;
    Moby *carrier;
    int upgraded;
    int count;
    MATRIX3 rotation;
    MATRIX3 world;
    VEC3 glow;
    Moby *found[16];

    moby->timer -= 1.0f;
    if (moby->timer <= 0.0f) {
        CuffLinkBomb_Explode__FP4MobyPC4VEC3(moby, &moby->pos.v);
        return;
    }

    state = moby->state;
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&state->rotation, &state->rotationSpeed, &state->targetRotation, 15.0f * (1.0f / 25.0f), 0.606530666f);
    upgraded = GADGET_GetCurrentPowerLevel__FUi(12) >= 3;
    if (upgraded) {
        CuffLinkBomb_AgeUpdate__FP4Mobyff(moby, state->config->radius * 0.4f, state->config->radius * 0.6f);
    }

    Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(&rotation, &state->rotation);
    Matrix3_Copy(&state->orientation, &rotation);
    MatrixMul__FP7MATRIX3PC7MATRIX3PC7MATRIX4(&world, &rotation, (const MATRIX4 *)state->carrier);
    {
        float scale = state->scale * state->scaleFactor;

        MatrixMul__FP7MATRIX417MatrixOpScaleEnumPC7MATRIX3fff((MATRIX4 *)moby, 0, &world, scale, scale, scale);
    }

    if (upgraded) {
        unsigned int color = ((int)((state->pulse + 1.0f) * 0.5f * 160.0f) << 24) | 0xFF;

        Vec3_AddScaled(&glow, &moby->pos.v, &moby->up, 0.225f);
        DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&glow, D_L01_003B1D38, 0.5f, 0.5f, color, 0, 0.3f, 0);
    }

    carrier = state->carrier;
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, &carrier->pos.v, 2.0f, 0x129, 0x101, 2, 1);
    if (count >= 2 || (count == 1 && found[0] != carrier)) {
        moby->pos = carrier->pos;
        CuffLinkBomb_Explode__FP4MobyPC4VEC3(moby, &moby->pos.v);
        if ((carrier->flags & 0xF) != 1) {
            if (!HUDHELP_WasShown__Fi(-0x177) && (unsigned char)RandomChance(0.25f)) {
                SHOW_HELP(D_L01_002A72B8, -0x177);
            } else if (!HUDHELP_WasShown__Fi(-0x178) && (unsigned char)RandomChance(0.25f)) {
                SHOW_HELP(D_L01_002A72C8, -0x178);
            } else if (!HUDHELP_WasShown__Fi(-0x179) && (unsigned char)RandomChance(0.25f)) {
                SHOW_HELP(D_L01_002A72D8, -0x179);
            }
        }
    }
}
