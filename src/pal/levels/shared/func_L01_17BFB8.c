/* func_L01_17BFB8 -- 688 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame work shared by every player character: applies the pending push and
 * rotation, updates ground, gains and aim, moves the moby along, runs the gadget
 * callback and advances a value that is kept between 0 and 1. The countdown is unsigned,
 * so its test below zero never succeeds; the original makes this test too.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC3 row[3]; } MATRIX3;

typedef struct PLAYER PLAYER;

typedef struct {
    char pad_00[0x30];
    VEC4 pos; /* 0x30 */
} Moby;

typedef struct {
    char pad_00[0xC];
    void (*update)(PLAYER *player, float dt); /* 0xC */
} GadgetState;

struct PLAYER {
    char pad_000[0x30];
    VEC4 pos;                    /* 0x030 */
    char pad_040[0xB8];
    VEC4 rotation;               /* 0x0F8 */
    VEC4 field_108;              /* 0x108 */
    char pad_118[0xA0];
    float field_1B8;             /* 0x1B8 */
    char pad_1BC[0x18];
    float easedHeight;           /* 0x1D4 */
    char pad_1D8[0x88];
    Moby *moby;                  /* 0x260 */
    int flags;                   /* 0x264 */
    unsigned char flag_268 : 1;  /* 0x268 */
    char pad_269[0x23];
    unsigned int field_28C;      /* 0x28C */
    char pad_290[0x10];
    float heightOffset;          /* 0x2A0 */
    char pad_2A4[0x24];
    VEC4 push;                   /* 0x2C8 */
    MATRIX3 turn;                /* 0x2D8 */
    char pad_2FC[0x278];
    GadgetState *gadgets;        /* 0x574 */
    char pad_578[0x1F4];
    float field_76C;             /* 0x76C */
    float field_770;             /* 0x770 */
};

extern VEC4 g_zeroVec4;
extern MATRIX3 g_identityMatrix3;

extern void HEALTHUP_Update__FP6PLAYER(PLAYER *player);
extern void func_L01_17C268(PLAYER *player);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC4 *out, const MATRIX3 *m, const VEC4 *v);
extern void PLAYER_UpdateGroundNormal__FP6PLAYER(PLAYER *player);
extern void PLAYER_SetDefaultGains__FP6PLAYER(PLAYER *player);
extern void PLAYER_UpdateAimMatrix__FP6PLAYER(PLAYER *player);
extern void CAMDRIVER_DisableCenterControl__Fv(void);
extern void SECANIM_CheckbRightArmSecStatus__FP6PLAYERb(PLAYER *player, unsigned char active);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void AddVec3(VEC4 *out, const VEC4 *v) {
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi) {
    return *v < *lo ? lo : (*hi < *v ? hi : v);
}

static __inline__ float ClampValue(float v, float lo, float hi) {
    return *Clamp(&v, &lo, &hi);
}

void func_L01_17BFB8(PLAYER *player, float dt) {
    HEALTHUP_Update__FP6PLAYER(player);
    func_L01_17C268(player);

    AddVec3(&player->pos, &player->push);
    player->easedHeight += player->push.y;
    CopyVec4(&player->push, &g_zeroVec4);

    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&player->rotation, &player->turn, &player->rotation);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&player->field_108, &player->turn, &player->field_108);
    player->turn = g_identityMatrix3;

    PLAYER_UpdateGroundNormal__FP6PLAYER(player);
    PLAYER_SetDefaultGains__FP6PLAYER(player);
    PLAYER_UpdateAimMatrix__FP6PLAYER(player);

    player->field_1B8 += 1.0f;
    if (player->field_28C != 0) {
        player->field_28C--;
        if (player->field_28C < 0.0f) {
            player->field_28C = 0;
        }
    }

    if (player->moby != 0) {
        CopyVec4(&player->moby->pos, &player->pos);
        player->moby->pos.y += player->heightOffset;
    }

    if (player->flags & 0x800100) {
        player->flags &= ~1;
    }
    if (!(player->flags & 0x80000000)) {
        CAMDRIVER_DisableCenterControl__Fv();
    }
    if (player->gadgets->update != 0) {
        player->gadgets->update(player, dt);
    }
    SECANIM_CheckbRightArmSecStatus__FP6PLAYERb(player, player->flag_268);

    player->field_76C = ClampValue(player->field_76C + player->field_770, 0.0f, 1.0f);
    player->field_770 = -1.0f / 25.0f;
}
