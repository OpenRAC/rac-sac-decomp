/* Update__25ControlledMoveToAttackPosf -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the enemy to its attack position while the chase asks for it, and turns
 * it on the spot toward the target while it waits or attacks.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} Moby;

typedef struct Navigate {
    float goalX; /* 0x00 */
    float goalZ; /* 0x04 */
} Navigate;

typedef struct SpringParams {
    float unk_00; /* 0x00 */
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turnSpring; /* 0x0C */
} NavigateParams;

typedef struct MoveParams {
    unsigned int moveAnim; /* 0x00 */
    unsigned int turnAnim; /* 0x04 */
    unsigned int idleAnim; /* 0x08 */
    float minFacing; /* 0x0C */
    const NavigateParams *navigate; /* 0x10 */
} MoveParams;

typedef struct Turn {
    float angle; /* 0x00 */
    float speed; /* 0x04 */
} Turn;

typedef struct AttackPosVars {
    int unk_00; /* 0x00 */
    Turn turn; /* 0x04 */
    unsigned int anim; /* 0x0C */
    int status; /* 0x10 */
} AttackPosVars;

typedef struct Controller {
    char pad_00[0xC];
    AttackPosVars *vars; /* 0x0C */
    Moby *moby; /* 0x10 */
} Controller;

typedef struct ControlledMoveToAttackPos {
    char pad_00[0x4];
    Controller *controller; /* 0x04 */
    char pad_08[0x4];
    const MoveParams *params; /* 0x0C */
    Navigate *navigate; /* 0x10 */
    Moby *enemy; /* 0x14 */
    unsigned int *attack; /* 0x18 */
} ControlledMoveToAttackPos;

extern float G_yClampDist;

extern float sqrtf(float x);
extern int EnemyController_UpdateChase__FP4MobyUi(Moby *moby, unsigned int attack);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *moby, float *turn, float *turnSpeed, const VEC3 *dir, const SpringParams *spring);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void SetAnim(AttackPosVars *vars, Moby *moby, unsigned int anim)
{
    if (vars->anim != anim) {
        vars->anim = anim;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.125f, 0, 1, 0.0f);
    }
}

static __inline__ void SetVec4(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void SetValidTarget(Navigate **navigate)
{
    VEC4 pos;

    SetVec4(&pos, (*navigate)->goalX, 0.0f, (*navigate)->goalZ, 1.0f);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(*navigate, &pos, 0, 0);
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(*navigate, (const VEC3 *)&pos, 1);
}

static __inline__ float DotXZ(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

void Update__25ControlledMoveToAttackPosf(ControlledMoveToAttackPos *self, float dt)
{
    AttackPosVars *vars = self->controller->vars;
    Moby *moby = self->controller->moby;
    int status = EnemyController_UpdateChase__FP4MobyUi(self->enemy, *self->attack);

    vars->status = status;
    switch (status) {
    case 1:
        SetAnim(vars, moby, self->params->moveAnim);
        SetValidTarget(&self->navigate);
        Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self->navigate, moby, self->params->navigate, 0, G_yClampDist);
        break;
    case 2:
    case 3: {
        VEC3 dir;

        Sub(&dir, ENEMYTARGET_GetTargetPos__FUi(0), (const VEC3 *)&moby->pos);
        Normalize(&dir);
        if (DotXZ(&dir, (const VEC3 *)&moby->forward) < self->params->minFacing) {
            SetAnim(vars, moby, self->params->turnAnim);
            GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &vars->turn.angle, &vars->turn.speed, &dir, &self->params->navigate->turnSpring);
        } else {
            SetAnim(vars, moby, self->params->idleAnim);
        }
        break;
    }
    }
    MOBY_Moved__FP4Moby(moby);
}
