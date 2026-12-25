/* func_L01_180650 -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the strafe animation that fits the movement direction relative to
 * the camera and blends the player's moby to it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct StrafeAnimations {
    unsigned int forward;                                 /* 0x00 */
    unsigned int left;                                    /* 0x04 */
    unsigned int right;                                   /* 0x08 */
    unsigned int back;                                    /* 0x0C */
} StrafeAnimations;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                                           /* 0x260 */
    unsigned int flags_00 : 20;                           /* 0x264 */
    unsigned int strafing : 1;
    unsigned int flags_21 : 11;
    char pad_268[0x14C];
    Moby *gun;                                            /* 0x3B4 */
    char pad_3B8[0x4];
    unsigned int strafeAnim;                              /* 0x3BC */
} PLAYER;

extern unsigned char g_cam_HasBeenUpdated;
extern VEC4 g_cam_worldMat[4];
extern float sqrtf(float x);
extern int GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(const VEC3 *a, const VEC3 *b);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int a, int b, float start);

static __inline__ const VEC4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? g_cam_worldMat : 0;
}

static __inline__ void PlayStrafeAnim(PLAYER *self, unsigned int anim)
{
    self->strafeAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, anim, 0.15f, 0, 1, 0.0f);
}

/* Scales the horizontal part of a vector to the given length. */
static __inline__ void SetFlatLength(VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 9.5367431640625e-7f)) {
        scale = length / sqrtf(scale);
        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

void func_L01_180650(PLAYER *self, const VEC3 *direction, const StrafeAnimations *anims)
{
    const VEC4 *camera;
    VEC3 forward;
    float dot;

    if (!self->strafing || self->gun == 0) {
        PlayStrafeAnim(self, anims->forward);
        return;
    }
    camera = GetCameraMatrix();
    forward.x = camera[2].x;
    forward.z = camera[2].z;
    forward.y = 0.0f;
    SetFlatLength(&forward, 1.0f);
    dot = direction->x * forward.x + direction->z * forward.z;
    if (dot >= 0.70710677f) {
        PlayStrafeAnim(self, anims->forward);
    } else if (dot <= -0.70710677f) {
        PlayStrafeAnim(self, anims->back);
    } else if (GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(&forward, direction)) {
        PlayStrafeAnim(self, anims->left);
    } else {
        PlayStrafeAnim(self, anims->right);
    }
}
