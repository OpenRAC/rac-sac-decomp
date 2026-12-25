/* Update__9QwarkIdlef -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Standing Qwark: either of two buttons ends his turn toward the camera; as long as that
 * turn lasts, he faces the way the camera looks. In levels 11 and 12 the turn is over once he
 * nearly faces it.
 * The y and w of the wanted direction are written twice: y is copied and then cleared, w is
 * cleared before and after the normalization. The result of the turning call is not used.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct Facing {
    VEC4 current;                           /* 0x00 */
    VEC4 wanted;                            /* 0x10 */
} Facing;

typedef struct QWARK {
    MATRIX4 matrix;                         /* 0x000 */
    char pad_040[0x54];
    unsigned int buttons;                   /* 0x094 */
    char pad_098[0x60];
    Facing facing;                          /* 0x0F8 */
    char pad_118[0x4C];
    float stick;                            /* 0x164 */
    char pad_168[0xFC];
    unsigned int flags;                     /* 0x264 */
} QWARK;

typedef struct QwarkStates {
    char pad_00[0x10];
    struct QWARK *player;                   /* 0x10 */
} QwarkStates;

typedef struct QwarkIdle {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkIdle;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern int G_levelId;

extern float PLAYER_SlerpForwardGainDamp__FP6PLAYER(QWARK *player);
extern float sqrtf(float x);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void CopyDirection(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 0.0f;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void Update__9QwarkIdlef(QwarkIdle *self, float time)
{
    QWARK *player = self->states->player;

    player->flags |= 0x20;
    if (player->buttons & 0x300) {
        player->flags &= ~0x100000;
    }
    if ((player->flags >> 20) & 1) {
        Facing *facing = &player->facing;
        const MATRIX4 *camera = GetCameraMatrix();
        const VEC4 *forward = camera ? &camera->forward : &player->matrix.forward;

        CopyDirection(&facing->wanted, forward);
        facing->wanted.y = 0.0f;
        Normalize(&facing->wanted);
        facing->wanted.w = 0.0f;
        player->stick = 1.0f;
        PLAYER_SlerpForwardGainDamp__FP6PLAYER(player);
        if ((G_levelId == 11 || G_levelId == 12) && Dot(&facing->wanted, &facing->current) >= 0.95f) {
            player->flags &= ~0x100000;
        }
    }
    player->flags |= 2;
}
