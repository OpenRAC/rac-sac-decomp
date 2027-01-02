/* Update__4Idlef -- 660 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Standing state of Clank: while a turn is requested he turns towards the
 * camera's heading, and every ten seconds without movement he plays the
 * fidget animation once. The w component of the turn target is
 * cleared twice, and its y component is copied and then overwritten with zero.
 * Whether the camera matrix has been updated is tested twice in a row.
 */

struct Moby;

typedef struct { float x, y, z, w; } VEC4;

typedef struct EasedDirection {
    VEC4 current;                           /* 0x00 */
    VEC4 target;                            /* 0x10 */
} EasedDirection;

typedef struct Player {
    VEC4 matrix[4];                         /* 0x000 */
    char pad_040[0x54];
    unsigned int buttons;                   /* 0x094 */
    char pad_098[0x60];
    EasedDirection heading;                 /* 0x0F8 */
    char pad_118[0x4C];
    float turnGain;                         /* 0x164 */
    char pad_168[0xF8];
    struct Moby *moby;                      /* 0x260 */
    unsigned int abilities;                 /* 0x264 */
    char pad_268[0x154];
    int anim;                               /* 0x3BC */
    char pad_3C0[0xE30];
    int clankFlags;                         /* 0x11F0 */
} Player;

typedef struct IdleData {
    int fidgetTimer;                        /* 0x00 */
} IdleData;

typedef struct StateContext {
    char pad_00[0xC];
    IdleData *data;                         /* 0x0C */
    Player *player;                         /* 0x10 */
} StateContext;

typedef struct Idle {
    int unk_00;
    StateContext *context;                  /* 0x04 */
} Idle;

extern unsigned char g_cam_HasBeenUpdated;
extern VEC4 g_cam_worldMat[4];
extern float fabsf(float x);
extern float sqrtf(float x);
extern float PLAYER_SlerpForwardGainDamp__FP6PLAYER(Player *player);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern void CLANK_UpdateOnGround__FP5CLANK(Player *clank);

static __inline__ VEC4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return g_cam_worldMat;
    }
    return 0;
}

static __inline__ void SetDirection(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 0.0f;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len2 < 9.5367431640625e-07f)) {
        float length = sqrtf(len2);
        float inv = 1.0f / length;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ int HasAbility(const Player *player, int bit)
{
    return (player->abilities >> bit) & 1;
}

typedef struct { unsigned char value; } Bool8;

static __inline__ Bool8 IsNearZero(float x)
{
    Bool8 r;

    r.value = fabsf(x) <= 1e-05f;
    return r;
}

void Update__4Idlef(Idle *self, float dt)
{
    Player *player = self->context->player;
    IdleData *data = self->context->data;

    player->abilities |= 0x22;
    if (player->buttons & 0x300) {
        player->abilities &= ~0x100000;
    }
    if (HasAbility(player, 20)) {
        EasedDirection *heading = &player->heading;
        const VEC4 *forward;

        if (CameraMatrix() != 0) {
            forward = CameraMatrix() + 2;
        } else {
            forward = &player->matrix[2];
        }
        SetDirection(&heading->target, forward);
        heading->target.y = 0.0f;
        Normalize(&heading->target);
        heading->target.w = 0.0f;
        player->turnGain = 1.0f;
        if (IsNearZero(PLAYER_SlerpForwardGainDamp__FP6PLAYER(player)).value) {
            player->abilities &= ~0x100000;
        }
    }
    if (player->anim == 0) {
        if (--data->fidgetTimer <= 0) {
            player->anim = 0xA0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0xA0, 0.15f, 0, 1, 0.0f);
            player->clankFlags &= ~2;
        }
    } else if (player->anim == 0xA0) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
            player->anim = 0;
            player->clankFlags |= 2;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0, 0.15f, 0, 1, 0.0f);
            data->fidgetTimer = 250;
        }
    }
    CLANK_UpdateOnGround__FP5CLANK(player);
}
