/* PLAYER_StrafeFallRestoreSpring__FP6PLAYERP9SPRING_V4 -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the saved movement spring back after a strafing fall, aims it along the
 * camera's level forward direction and turns the player towards it.
 * As in the retail code, the direction's y is copied and then overwritten with zero,
 * and its w is set to zero twice.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct SPRING_V4 {
    VEC4 value;                     /* 0x00 */
    VEC4 target;                    /* 0x10 */
    char pad_20[0x10];
    float gain;                     /* 0x30 */
    char pad_34[0x8];
} SPRING_V4;

typedef struct PLAYER {
    char pad_000[0xBC];
    SPRING_V4 strafe;               /* 0x0BC */
    SPRING_V4 current;              /* 0x0F8 */
    char pad_134[0x30];
    float controlStrength;          /* 0x164 */
} PLAYER;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern float sqrtf(float x);
extern void GU_CopySpring_V4__FP9SPRING_V4T0b(SPRING_V4 *dst, SPRING_V4 *src, int copyAll);
extern float PLAYER_SlerpForwardGainDamp__FP6PLAYER(PLAYER *player);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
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
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

void PLAYER_StrafeFallRestoreSpring__FP6PLAYERP9SPRING_V4(PLAYER *self, SPRING_V4 *spring)
{
    SPRING_V4 *current = &self->current;

    GU_CopySpring_V4__FP9SPRING_V4T0b(&self->strafe, current, 0);
    GU_CopySpring_V4__FP9SPRING_V4T0b(current, spring, 0);
    current->gain = 0.05f;
    SetDirection(&current->target, &GetCameraMatrix()->row[2]);
    current->target.y = 0.0f;
    Normalize(&current->target);
    current->target.w = 0.0f;
    self->controlStrength = 1.0f;
    PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
}
