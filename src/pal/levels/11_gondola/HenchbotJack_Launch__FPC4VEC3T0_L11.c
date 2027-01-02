/* HenchbotJack_Launch__FPC4VEC3T0 -- 232 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a jack-in-the-box henchbot at a position, facing the launch direction and
 * flying along it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct HenchbotJackContent {
    char pad_00[0x5C];
    VEC3 velocity;                  /* 0x5C */
} HenchbotJackContent;

typedef struct Moby {
    VEC3 left;                      /* 0x00 */
    float pad_0C;
    VEC3 up;                        /* 0x10 */
    float pad_1C;
    VEC3 forward;                   /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    HenchbotJackContent *content;   /* 0x58 */
} Moby;

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

extern const MATRIX4 g_identityMatrix;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
    const MATRIX4 *matrix, int form);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *up, const VEC3 *forward);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ScaleVector(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

Moby *HenchbotJack_Launch__FPC4VEC3T0(const VEC3 *pos, const VEC3 *direction)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x28130DD7, 0x28130DD7, &g_identityMatrix, 0);

    if (moby == 0)
        return 0;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&moby->left, &moby->up, direction);
    CopyVector(&moby->forward, direction);
    CopyVector(&moby->pos, pos);
    ScaleVector(&moby->content->velocity, direction, 20.0f * (1.0f / 25.0f));
    return moby;
}
