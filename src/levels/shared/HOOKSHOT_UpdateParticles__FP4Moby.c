/* HOOKSHOT_UpdateParticles__FP4Moby -- 2700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the hypershot beam and moves its end from the gun to the hook. Each call adds to the
 * progress of the beam, which stops at one. While the player keeps the shot held, a beam that has
 * reached the hook attaches the player: it plays the animation, stores the distance to the hook and
 * either the starting direction (pull) or the starting position (swing). When the player lets go
 * before that, the shot is cancelled. The beam is then drawn as a row of line particles from the gun
 * to its current end, with glows at the gun and flames at the end.
 * The retail code also tests the address of the player's pad, which is never null. It copies the
 * fourth component of the end of the beam and of the first segment end, which are never set, and
 * that of the row's start, which is never read. The first three components of the row's start are
 * copied from the gun position and then overwritten, and the height of the pull direction is computed
 * and then set to zero. The progress is tested against both ends of the easing again for each of the
 * three components of the end of the beam.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 right, up, at, pos; } MATRIX4;
typedef struct ParticleTypeC ParticleTypeC;
typedef struct Glow Glow;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int name;              /* 0x30 */
} MobyType;

typedef struct HookData {
    char pad_00[0x1D];
    unsigned char isPull;           /* 0x1D */
} HookData;

struct RATCHET;

typedef struct GunData {
    char pad_00[0xB0];
    int isFiring;                   /* 0xB0 */
    char pad_B4[4];
    struct RATCHET *player;         /* 0xB8 */
} GunData;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[4];
    GunData *data;                  /* 0x48 */
    char pad_4C[8];
    HookData *hook;                 /* 0x54 */
} Moby;

typedef struct Pad {
    char pad_00[0x14];
    unsigned int held;              /* 0x14 */
} Pad;

typedef struct RATCHET {
    MATRIX4 matrix __attribute__((aligned(16))); /* 0x000 */
    char pad_040[0x40];
    Pad pad;                        /* 0x080 */
    char pad_098[0x260 - 0x98];
    Moby *moby;                     /* 0x260 */
    unsigned char flags_00 : 5;     /* 0x264 */
    unsigned char canFire : 1;
    unsigned char flags_06 : 2;
    char pad_265[0x344 - 0x265];
    int mode;                       /* 0x344 */
    char pad_348[0x371 - 0x348];
    unsigned char enabled;          /* 0x371 */
    char pad_372[0x3B4 - 0x372];
    Moby *gun;                      /* 0x3B4 */
    char pad_3B8[4];
    int anim;                       /* 0x3BC */
    char pad_3C0[0xAB4 - 0x3C0];
    short state;                    /* 0xAB4 */
    char pad_AB6[4];
    unsigned short nextState;       /* 0xABA */
    char pad_ABC[0xBEC - 0xABC];
    int substate;                   /* 0xBEC */
    float swingTime;                /* 0xBF0 */
    float swingRate;                /* 0xBF4 */
    float distance;                 /* 0xBF8 */
    float speed;                    /* 0xBFC */
    Moby *hook;                     /* 0xC00 */
    float progress;                 /* 0xC04 */
    float phase;                    /* 0xC08 */
    VEC4 start;                     /* 0xC0C */
    VEC3 dir;                       /* 0xC1C */
    char pad_C28[0xC3D - 0xC28];
    unsigned char field_C3D;        /* 0xC3D */
    char pad_C3E;
    unsigned char glowing;          /* 0xC3F */
} RATCHET;

extern const VEC4 g_hookshot_fx_ofs;
extern VEC4 G_ZeroVector;
extern MATRIX4 g_cam_worldMat;
extern float sqrtf(float x);
extern int RATCHET_IsDying__FPC7RATCHET(const RATCHET *player);
extern int WEAPON_GetCurrWeapMode__FP6PLAYER(RATCHET *player);

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, unsigned char restart, unsigned char loop,
    float start);

extern void Hookshot_Connect__FP4Moby(Moby *hook);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *mtx, const VEC4 *in);

extern Glow *MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(int system, float life, float fade,
    unsigned int color, Moby *moby, const VEC4 *offset, int joint, unsigned int flags, float size, int blend, int b);

extern ParticleTypeC *SimpleLinePart_Spawn__FUcPC4VEC4T1fP4VEC4UiUifUcUc14DRAW_BlendMode16ParticleTexturesbT12_(
    unsigned char layer, const VEC4 *start, const VEC4 *end, float width, VEC4 *velocity, unsigned int startColor,
    unsigned int endColor, float life, unsigned char fadeIn, unsigned char fadeOut, int blendMode, int texture,
    int flagA, int flagB);

extern void SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(unsigned int system, const VEC4 *pos,
    const VEC4 *velocity, float drag, float size, unsigned int color, unsigned int colorEnd, float life, float spin,
    float sizeEnd, void *mtx, int blend, unsigned int flags);

static __inline__ float *Min(float *a, float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float Lowest(float a, float b)
{
    return *Min(&a, &b);
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = t * b->x + a->x;
    out->y = t * b->y + a->y;
    out->z = t * b->z + a->z;
}

static __inline__ void Sum(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Multiply(VEC3 *out, float scale, const VEC3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static __inline__ void Scale(VEC3 *out, float scale)
{
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return x * x + y * y + z * z;
}

static __inline__ float Distance(const VEC3 *a, const VEC3 *b)
{
    return sqrtf(DistanceSq(a, b));
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float sq = LengthSq(v);

    if (!(sq < 9.5367431640625e-7f)) {
        float scale = length / sqrtf(sq);

        Scale(v, scale);
    }
}

static __inline__ float EaseInOut(const float *from, const float *to, float t)
{
    if (t <= 9.99999975e-05f)
        return *from;
    if (t >= 0.999000013f)
        return *to;
    return (*to - *from) * (t * t * -2.0f * t + t * t * 3.0f) + *from;
}

static __inline__ void Ease(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    out->x = EaseInOut(&from->x, &to->x, t);
    out->y = EaseInOut(&from->y, &to->y, t);
    out->z = EaseInOut(&from->z, &to->z, t);
}

typedef struct Bool { unsigned char value; } Bool;

static __inline__ Bool IsWeaponEnabled(const RATCHET *player)
{
    Bool result;

    result.value = player->enabled && player->mode != 1;
    return result;
}

static __inline__ int IsHookshotMode(int mode)
{
    return mode == 7;
}

static __inline__ Bool IsReleased(RATCHET *player, const Pad *pad)
{
    int mode = WEAPON_GetCurrWeapMode__FP6PLAYER(player);
    Bool result;

    result.value = player->gun == 0 || !player->canFire || !IsWeaponEnabled(player).value || !IsHookshotMode(mode)
        || !(pad->held & 0x40);
    return result;
}

void HOOKSHOT_UpdateParticles__FP4Moby(Moby *moby)
{
    RATCHET *player = moby->data->player;
    VEC4 start;
    VEC4 end;
    VEC3 delta;
    VEC3 step;
    VEC4 from;
    VEC4 to;
    VEC3 toCamera;
    const MATRIX4 *camera;
    float length;
    float scale;
    int count;
    int i;

    if (player->hook == 0)
        return;
    if (moby->type->name != 0x4B6F098C)
        return;
    if (RATCHET_IsDying__FPC7RATCHET(player))
        return;
    player->progress = Lowest(player->progress + 0.2f, 1.0f);
    if (player->state != 0x21 && player->nextState == 999) {
        if (player->progress >= 1.0f) {
            player->field_C3D = 0;
            player->state = 0x21;
            player->anim = 0x3B;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x3B, 0.1f, 0, 1, 0.0f);
            Hookshot_Connect__FP4Moby(player->hook);
            player->distance = Distance((VEC3 *)&player->matrix.pos, (VEC3 *)&player->hook->matrix.pos);
            if (player->hook->hook->isPull) {
                player->substate = 4;
                Subtract(&player->dir, (VEC3 *)&player->hook->matrix.pos, (VEC3 *)&player->matrix.pos);
                player->dir.y = 0.0f;
                SetLength(&player->dir, 0.1f);
            } else {
                player->substate = 3;
                player->distance -= 1.0f;
                Copy(&player->start, &player->matrix.pos);
            }
            player->speed = 0.0f;
            player->swingTime = 0.0f;
            if (player->distance > 3.0f)
                player->swingRate = 0.4f / (player->distance - 3.0f);
            else
                player->swingRate = 1.0f;
        } else {
            const Pad *pad = &player->pad;

            if (pad != 0 && IsReleased(player, pad).value) {
                player->gun->data->isFiring = 0;
                player->gun->data->player = player;
                player->nextState = 0;
                return;
            }
        }
    }
    if (player->glowing)
        return;
    player->glowing = 1;
    MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(1, 0.25f, 0.01f, 0xFF30FFFF, moby, &g_hookshot_fx_ofs, -1, 0x7E, 2.0f, 3, 0);
    MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(0, 0.5f, 0.01f, 0xFF00FF00, moby, &g_hookshot_fx_ofs, -1, 0x7E, 2.0f, 3, 0);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&start, &moby->matrix, &g_hookshot_fx_ofs);
    Ease((VEC3 *)&end, (VEC3 *)&start, (VEC3 *)&player->hook->matrix.pos, player->progress);
    Subtract(&delta, (VEC3 *)&end, (VEC3 *)&start);
    length = sqrtf(LengthSq(&delta));
    count = (int)(length / 0.4f);
    if (__builtin_fabsf(length) < 9.99999975e-05f)
        return;
    scale = 0.4f / length;
    Multiply(&step, scale, &delta);
    Copy(&from, &start);
    AddScaled((VEC3 *)&from, (VEC3 *)&start, &step, player->phase);
    Sum((VEC3 *)&to, (VEC3 *)&from, &step);
    for (i = 0; i < count; i++) {
        if (i == count - 1)
            Copy(&to, &end);
        SimpleLinePart_Spawn__FUcPC4VEC4T1fP4VEC4UiUifUcUc14DRAW_BlendMode16ParticleTexturesbT12_(
            1, &start, &to, 0.4f, &G_ZeroVector, i == 0 ? 0xFF00 : 0x4000FF00, 0x4000FF00, 2.0f, 0, 0, 1, 7, 1, 0);
        SimpleLinePart_Spawn__FUcPC4VEC4T1fP4VEC4UiUifUcUc14DRAW_BlendMode16ParticleTexturesbT12_(
            0, &start, &to, 0.05f, &G_ZeroVector, 0xFF40FFFF, 0xFF40FFFF, 2.0f, 0, 0, 3, 8, 1, 0);
        Copy(&start, &to);
        Add((VEC3 *)&to, &step);
    }
    camera = &g_cam_worldMat;
    Subtract(&toCamera, (VEC3 *)&camera->pos, (VEC3 *)&start);
    SetLength(&toCamera, 0.3f);
    Add((VEC3 *)&start, &toCamera);
    SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(1, &start, &G_ZeroVector, 0.0f, 1.0f, 0xFF30FFFF, 0xFF30FFFF, 0.07f, 0.0f, 0.01f, 0, 3, 0x7E);
    SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(0, &start, &G_ZeroVector, 0.0f, 0.5f, 0xFF00FF00, 0xFF00FF00, 0.07f, 0.0f, 0.01f, 0, 3, 0x7E);
    player->phase += 0.3f;
    if (player->phase > 1.0f)
        player->phase -= 1.0f;
}
