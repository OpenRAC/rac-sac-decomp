/* PLAYER_StrafeFallBeforeMovement__FP6PLAYERP9SPRING_V4b -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Before the movement of a fall, saves the movement spring and replaces it with the
 * strafe one when ability bit 20 is set, unk_3B4 is present and, if checkCamera is
 * set, the strafe direction points against the camera's forward row; otherwise the
 * strafe spring is set to the current movement. Tells whether the swap was made.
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
    char pad_20[0x1C];
} SPRING_V4;

typedef struct PLAYER {
    char pad_000[0xBC];
    SPRING_V4 strafe;               /* 0x0BC */
    SPRING_V4 current;              /* 0x0F8 */
    char pad_134[0x130];
    unsigned int abilities;         /* 0x264 */
    char pad_268[0x14C];
    void *unk_3B4;                  /* 0x3B4 */
} PLAYER;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern void GU_CopySpring_V4__FP9SPRING_V4T0b(SPRING_V4 *dst, SPRING_V4 *src, int copyAll);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int PLAYER_StrafeFallBeforeMovement__FP6PLAYERP9SPRING_V4b(PLAYER *self, SPRING_V4 *saved, int checkCamera)
{
    SPRING_V4 *strafe = &self->strafe;
    SPRING_V4 *current = &self->current;
    int swapped = 0;

    if (((self->abilities >> 20) & 1) && self->unk_3B4 != 0) {
        if (!checkCamera || Dot(&strafe->value, &GetCameraMatrix()->row[2]) < 0.0f) {
            swapped = 1;
        }
    }
    if (swapped) {
        GU_CopySpring_V4__FP9SPRING_V4T0b(saved, current, 0);
        GU_CopySpring_V4__FP9SPRING_V4T0b(current, strafe, 0);
    } else {
        GU_CopySpring_V4__FP9SPRING_V4T0b(strafe, current, 0);
    }
    return swapped;
}
