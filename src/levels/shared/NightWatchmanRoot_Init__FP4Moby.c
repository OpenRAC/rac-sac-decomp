/* NightWatchmanRoot_Init__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the spotlight one unit above the watchman, shining straight down.
 * Two heights are written twice: that of the spotlight is copied, then raised by
 * one unit, and that of the lamp is cleared, then raised by one unit.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct WatchmanVars {
    char pad_00[0x08];
    VEC3 spotPos;                           /* 0x08 */
    VEC3 spotDir;                           /* 0x14 */
    VEC3 lampPos;                           /* 0x20 */
} WatchmanVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    WatchmanVars *vars;                     /* 0x58 */
} Moby;

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void NightWatchmanRoot_Init__FP4Moby(Moby *moby)
{
    WatchmanVars *vars = moby->vars;

    Copy(&vars->spotPos, &moby->pos);
    vars->spotPos.y += 1.0f;
    vars->spotDir.x = 0.0f;
    vars->spotDir.y = -1.0f;
    vars->spotDir.z = 0.0f;
    Set(&vars->lampPos, 0.0f, 0.0f, 0.0f);
    vars->lampPos.y += 1.0f;
}
