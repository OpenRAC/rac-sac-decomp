/* ClankSnowboard_UpdateDash__FP4Moby -- 568 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sideways dash of the snowboard: a shoulder button starts it, a spring slides
 * the board aside while it pushes what it meets, and it ends at rest.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct SnowboardVars {
    char pad_00[0x1E];
    unsigned char onGround;     /* 0x1E */
    char pad_1F[0x25];
    VEC3 velocity;              /* 0x44 */
    char pad_50[0x24];
    int flags;                  /* 0x74 */
    char pad_78[0x7C];
    float dashPos;              /* 0xF4 */
    float dashVel;              /* 0xF8 */
    char pad_FC[0x60];
    int anim;                   /* 0x15C */
    char pad_160[0xC];
    int dashFlags;              /* 0x16C */
} SnowboardVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    SnowboardVars *vars;        /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x94];
    unsigned int controller;    /* 0x94 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L08_00224340;
extern float fabsf(float x);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int blend);
extern int CONTROLLER_GetWorldButtonL__FUi(unsigned int controller);
extern int CONTROLLER_GetWorldButtonR__FUi(unsigned int controller);
extern void ClankSnowboard_SnapToMixedAnim__FP4Moby(Moby *moby);
extern void ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(Moby *moby, int anim);
extern void ClankSnowboard_PushSphere__FP4MobyPC4VEC3(Moby *moby, const VEC3 *pos);

static __inline__ void SpringTo(float *x, float *vel, float goal, float step, float decay)
{
    float d = *x - goal;
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *vel = v - n * step;
    *x = n + goal;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ClankSnowboard_UpdateDash__FP4Moby(Moby *moby)
{
    SnowboardVars *vars = moby->vars;

    if ((vars->anim == 8 || vars->anim == 9) && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        if (vars->onGround)
            ClankSnowboard_SnapToMixedAnim__FP4Moby(moby);
        else
            ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 6);
    }
    if (vars->dashFlags & 1) {
        VEC3 pos;

        SpringTo(&vars->dashPos, &vars->dashVel, 0.0f, 7.0f * (1.0f / 25.0f), 0.79188955f);
        vars->velocity.x += vars->dashPos;
        CopyVec(&pos, &moby->pos);
        pos.x = vars->dashPos > 0.0f ? pos.x + D_L08_00224340.x : pos.x - D_L08_00224340.x;
        pos.y += D_L08_00224340.y;
        pos.z += D_L08_00224340.z;
        ClankSnowboard_PushSphere__FP4MobyPC4VEC3(moby, &pos);
        if (fabsf(vars->dashPos) < 0.5f * (1.0f / 25.0f))
            vars->dashFlags &= ~1;
    } else {
        unsigned int controller = g_pActivePlayer->controller;

        if (CONTROLLER_GetWorldButtonL__FUi(controller) && !(vars->flags & 1)) {
            vars->dashPos = 6.0f * (1.0f / 25.0f);
            vars->dashVel = 0.0f;
            vars->dashFlags |= 1;
            ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 8);
        } else if (CONTROLLER_GetWorldButtonR__FUi(controller) && !(vars->flags & 1)) {
            vars->dashPos = -6.0f * (1.0f / 25.0f);
            vars->dashVel = 0.0f;
            vars->dashFlags |= 1;
            ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 9);
        }
    }
}
