/* FlamethrowerPen_PostAnimCallback__FP4Moby -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the nozzle bone's matrix, with its axes rotated so that the flame
 * points forward, in the pen's variables, then runs the flame collision while
 * the pen is firing and queues its drawing when a callback was requested.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 fwd;                       /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct PenVars {
    char pad_00[8];
    MATRIX4 nozzle;                 /* 0x08 */
} PenVars;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    PenVars *vars;                  /* 0x58 */
} Moby;

typedef struct PLAYER PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned char g_ftShouldAddCallback;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(Moby *moby, MATRIX4 *mtx, unsigned int bone, int flag, int t);
extern void FlamethrowerPen_DoCollision__FP4Moby(Moby *self);
extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern void FlamethrowerPen_Draw__FP4Moby(Moby *self);

static __inline__ void CopyAxis(VEC4 *d, const VEC4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void CopyMatrix(MATRIX4 *d, const MATRIX4 *s)
{
    d->fwd.x = s->fwd.x;
    d->fwd.y = s->fwd.y;
    d->fwd.z = s->fwd.z;
    d->fwd.w = s->fwd.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

static __inline__ void AddScaled(VEC4 *d, const VEC4 *v, float scale)
{
    d->x += v->x * scale;
    d->y += v->y * scale;
    d->z += v->z * scale;
}

void FlamethrowerPen_PostAnimCallback__FP4Moby(Moby *self)
{
    PenVars *vars = self->vars;
    MATRIX4 mtx;
    VEC4 axis;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &mtx, 5, 1, 0);
    CopyAxis(&axis, &mtx.fwd);
    CopyAxis(&mtx.fwd, &mtx.up);
    CopyAxis(&mtx.up, &mtx.right);
    CopyAxis(&mtx.right, &axis);
    CopyMatrix(&vars->nozzle, &mtx);
    AddScaled(&vars->nozzle.pos, &vars->nozzle.up, 0.0f);

    if (self->mode == 0x18)
        FlamethrowerPen_DoCollision__FP4Moby(self);
    if (g_ftShouldAddCallback) {
        g_ftShouldAddCallback = 0;
        if (!CLANK_IsDisguised__FP6PLAYER(g_pActivePlayer))
            FlamethrowerPen_Draw__FP4Moby(self);
    }
}
