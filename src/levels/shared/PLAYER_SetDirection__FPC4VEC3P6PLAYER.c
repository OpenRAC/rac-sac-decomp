/* PLAYER_SetDirection__FPC4VEC3P6PLAYER -- 600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the player basis (right, up, forward) from a forward vector, defaulting to the active player.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_03A100.c (LEVEL_01:0x03A100).
 */
typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct PLAYER {
    float right[4];         /* 0x00 */
    float up[4];            /* 0x10 */
    float fwd[4];           /* 0x20 */
    char pad_30[0xC8];
    float dir[4];           /* 0xF8 */
    float dir2[4];          /* 0x108 */
} PLAYER;

extern float sqrtf(float x);
extern PLAYER *g_pActivePlayer;
extern float G_UpVector[3];

static __inline__ void Copy3(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ void Copy4(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

static __inline__ void Cross3(float *out, float *a, float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ void Norm3(float *v)
{
    float len;

    len = 1.0f / sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    v[0] = len * v[0];
    v[1] = len * v[1];
    v[2] = len * v[2];
}

static __inline__ void Norm3Safe(float *v)
{
    float len2;
    float inv;

    len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v[0] = v[0] * inv;
    v[1] = v[1] * inv;
    v[2] = v[2] * inv;
}

void PLAYER_SetDirection__FPC4VEC3P6PLAYER(const VEC3 *in, PLAYER *player)
{
    if (player == 0) {
        player = g_pActivePlayer;
    }
    Copy3(player->dir, (const float *)in);
    Norm3(player->dir);
    Copy3(player->dir2, player->dir);
    Copy4(player->fwd, player->dir);
    Cross3(player->right, G_UpVector, player->fwd);
    player->right[3] = 0.0f;
    Norm3Safe(player->right);
    Cross3(player->up, player->fwd, player->right);
    player->up[3] = 0.0f;
}
