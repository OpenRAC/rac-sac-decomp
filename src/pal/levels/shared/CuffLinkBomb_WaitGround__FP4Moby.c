/* CuffLinkBomb_WaitGround__FP4Moby -- 572 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps the bomb on the ground while its fuse runs down and detonates it when the
 * time is over, a target comes close or the Moby it lies on is no longer valid.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC3 up;                    /* 0x10 */
    float unk_1C;
    VEC4 fwd;                   /* 0x20 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    void *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
} Moby;

typedef struct MoverMoby {
    char pad_00[0x70];
    Moby *ground;               /* 0x70 */
} MoverMoby;

typedef struct CuffLinkBombState {
    char pad_00[0x38];
    float scale;                /* 0x38 */
    char pad_3C[0x1C];
    QUAT targetRotation;        /* 0x58 */
    QUAT rotation;              /* 0x68 */
    float rotationSpeed;        /* 0x78 */
    char pad_7C[8];
    int blinkTimer;             /* 0x84 */
    unsigned char delayed;      /* 0x88 */
    char pad_89[0xB];
    float pulse;                /* 0x94 */
    char pad_98[4];
    MoverMoby mover;            /* 0x9C */
} CuffLinkBombState;

extern unsigned int D_L01_003B1D38;

extern void CuffLinkBomb_Explode__FP4MobyPC4VEC3(Moby *moby, const VEC3 *pos);
extern void CuffLinkBomb_AgeUpdate__FP4Mobyff(Moby *moby, float inner, float outer);
extern int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern void Quat_ConvertToMatrixSavePos__FP7MATRIX4PC4QUAT(MATRIX4 *m, const QUAT *q);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *pos, unsigned int texture, float width, float height, unsigned int color, int blend, float bias, int flag);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(MoverMoby *mover);

static __inline__ void Vec3_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void CuffLinkBomb_WaitGround__FP4Moby(Moby *self)
{
    CuffLinkBombState *state = self->state;
    int upgraded;
    VEC3 glow;
    Moby *found[16];

    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        CuffLinkBomb_Explode__FP4MobyPC4VEC3(self, &self->pos);
        return;
    }

    if (--state->blinkTimer < -11) {
        state->blinkTimer = 12;
    }
    upgraded = GADGET_GetCurrentPowerLevel__FUi(12) >= 3;
    if (upgraded) {
        CuffLinkBomb_AgeUpdate__FP4Mobyff(self, 0.5f, 0.75f);
    }

    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&state->rotation, &state->rotationSpeed, &state->targetRotation, 15.0f * (1.0f / 25.0f), 0.606530666f);
    Quat_ConvertToMatrixSavePos__FP7MATRIX4PC4QUAT((MATRIX4 *)self, &state->rotation);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, (MATRIX4 *)self, state->scale, state->scale, state->scale);

    if (upgraded) {
        unsigned int color = ((int)((state->pulse + 1.0f) * 0.5f * 160.0f) << 24) | 0xFF;

        Vec3_AddScaled(&glow, &self->pos, &self->up, 0.21f);
        DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&glow, D_L01_003B1D38, 0.5f, 0.5f, color, 0, 0.3f, 0);
    }

    if (!state->delayed
        && MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, &self->pos, 2.0f, 0x129, 0x101, 2, 1) > 0) {
        CuffLinkBomb_Explode__FP4MobyPC4VEC3(self, &self->pos);
        return;
    }

    MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(&state->mover);
    if (state->mover.ground != 0 && (state->mover.ground->flags & 7) != 1) {
        CuffLinkBomb_Explode__FP4MobyPC4VEC3(self, &self->pos);
    }
}
