/* DamPowerup_UpdateType__FP8MobyType -- 1024 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the powerup respawn timer while the dam is leaking. Once it expires,
 * drops two powerups at random spots, then a third one when both are gone,
 * and restarts the cycle after the third is gone too.
 */

typedef struct { float x, y; } VEC2;
typedef struct { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 at;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;                     /* 0x64 */
} Moby;

struct MobyType;

extern float D_L27_0020BA68;                /* time until the next drop */
extern Moby *D_L27_0020BA60[2];             /* the first two powerups */
extern Moby *D_L27_0020BA5C;                /* the third powerup */
extern const unsigned int D_L27_00242A48[]; /* object ids of the powerups */
extern const MATRIX4 g_identityMatrix;

extern int DamLeak_AreAnyLeaking__Fv(void);
extern int DamLawnmower_IsActive__Fv(void);
extern Moby *DamStampede_GetActive__Fv(void);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type,
    unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);

#define COPY_VEC4(dst, src) \
    ((dst).x = (src).x, (dst).y = (src).y, (dst).z = (src).z, (dst).w = (src).w)

#define COPY_MATRIX(dst, src) \
    (COPY_VEC4((dst).at, (src).at), COPY_VEC4((dst).left, (src).left), \
     COPY_VEC4((dst).up, (src).up), COPY_VEC4((dst).pos, (src).pos))

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float high)
{
    return Random() * (high - low) + low;
}

void DamPowerup_UpdateType__FP8MobyType(struct MobyType *type)
{
    MATRIX4 mtx;
    VEC2 pairDir;
    VEC2 lastDir;

    if (DamLeak_AreAnyLeaking__Fv() && !DamLawnmower_IsActive__Fv() && !DamStampede_GetActive__Fv()) {
        D_L27_0020BA68 -= 1.0f / 25.0f;
    }
    if (D_L27_0020BA68 <= 0.0f && !HUDHELP_IsHelpShowing__Fv()) {
        if (D_L27_0020BA60[0] == 0) {
            unsigned int i;

            COPY_MATRIX(mtx, g_identityMatrix);
            mtx.pos.y = 5.0f;
            for (i = 0; i < 2; i++) {
                float angle = Random() * 2.0f * 3.14159265f;
                float maxRadius = 18.0f;
                float radius;

                pairDir.x = cosf(angle);
                pairDir.y = sinf(angle);
                radius = RandomRange(0.0f, maxRadius);
                mtx.pos.x += pairDir.x * radius;
                mtx.pos.z += pairDir.y * radius;
                D_L27_0020BA60[i] = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(
                    type, D_L27_00242A48[2], &mtx, 0xFF, 0);
            }
        } else if (!(D_L27_0020BA60[0]->flags & 1) && !(D_L27_0020BA60[1]->flags & 1)) {
            if (D_L27_0020BA5C == 0) {
                float angle;
                float maxRadius;
                float radius;

                COPY_MATRIX(mtx, g_identityMatrix);
                mtx.pos.y = 5.0f;
                angle = Random() * 2.0f * 3.14159265f;
                maxRadius = 18.0f;
                lastDir.x = cosf(angle);
                lastDir.y = sinf(angle);
                radius = RandomRange(0.0f, maxRadius);
                mtx.pos.x += lastDir.x * radius;
                mtx.pos.z += lastDir.y * radius;
                D_L27_0020BA5C = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(
                    type, D_L27_00242A48[3], &mtx, 0xFF, 0);
            } else if (!(D_L27_0020BA5C->flags & 1)) {
                unsigned int i;

                D_L27_0020BA5C = 0;
                for (i = 0; i < 2; i++) {
                    D_L27_0020BA60[i] = 0;
                }
                D_L27_0020BA68 = 15.0f;
            }
        }
    }
}
