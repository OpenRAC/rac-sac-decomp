/* CuffLinkBomb_UpdateLaunch__FP4Moby -- 2168 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the thrown bomb towards its target, if it has one, and draws its trail
 * and glow. On contact the bomb explodes, hits an enemy or sticks to the surface.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;     /* 0x4B */
} MobyType;

typedef struct Moby {
    VEC3 right;                 /* 0x00 */
    float unk_0C;
    VEC3 up;                    /* 0x10 */
    float unk_1C;
    VEC3 fwd;                   /* 0x20 */
    float unk_2C;
    VEC3 pos;                   /* 0x30 */
    float unk_3C;
    MobyType *type;             /* 0x40 */
    char pad_44;
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x11];
    void *state;                /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
} Moby;

typedef struct RIBBON_Linear2DFlatGroup {
    char pad_00[0x18];
} RIBBON_Linear2DFlatGroup;

typedef struct RIBBON_Linear2DPoint {
    VEC3 pos;                   /* 0x00 */
    VEC3 dir;                   /* 0x0C */
    float alpha;                /* 0x18 */
} RIBBON_Linear2DPoint;

typedef struct MoverMoby {
    char pad_00[0x70];
    Moby *ground;               /* 0x70 */
    char pad_74[0x18];
} MoverMoby;

typedef struct CuffLinkBombState {
    char pad_00[0x10];
    Moby *target;               /* 0x010 */
    float springSpeed;          /* 0x014 */
    float timeToTarget;         /* 0x018 */
    VEC3 velocity;              /* 0x01C */
    VEC3 blastPos;              /* 0x028 */
    int unk_34;
    float scale;                /* 0x038 */
    RIBBON_Linear2DFlatGroup ribbons;   /* 0x03C */
    char pad_54[4];
    QUAT targetRotation;        /* 0x058 */
    QUAT rotation;              /* 0x068 */
    float rotationSpeed;        /* 0x078 */
    float angle;                /* 0x07C */
    char pad_80[8];
    unsigned char delayed;      /* 0x088 */
    char pad_89[0x13];
    MoverMoby mover;            /* 0x09C */
    char pad_128[0x28];
    MATRIX4 blastMatrix;        /* 0x150 */
    unsigned char hasOrientation;   /* 0x190 */
} CuffLinkBombState;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    int unk_0C;
    Moby *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
    int unk_18[2];
} CollSurfaceInfo;

typedef struct SoundParams {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    unsigned int sound;         /* 0x10 */
    unsigned char flag;         /* 0x14 */
} SoundParams;

typedef struct GadgetData {
    char pad_00[0x5C];
    int skin;                   /* 0x5C */
} GadgetData;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;      /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;
extern SoundParams D_L01_002ABAF0;
extern float D_L01_002A7228;
extern unsigned int D_L01_002AB968[];
extern unsigned int D_L01_003B1D2C;
extern unsigned int D_L01_003B1D30;

extern float sqrtf(float x);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern unsigned int CONTROLLER_GetButtonsDown__FUi(unsigned int pad);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int sound, int flag);
extern void CuffLinkBomb_Explode__FP4MobyPC4VEC3(Moby *moby, const VEC3 *pos);
extern void CuffLinkBomb_HitEnemy__FP4MobyT0(Moby *moby, Moby *enemy);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX4(QUAT *q, const MATRIX4 *m);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *q, const MATRIX3 *m);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(VEC3 *right, VEC3 *fwd, const VEC3 *up, const VEC3 *at, const VEC3 *left);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *right, VEC3 *fwd, const VEC3 *up);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX3 *in);
extern void MatrixMul__FP7MATRIX317MatrixOpScaleEnumPC7MATRIX4fff(MATRIX3 *out, int op, const MATRIX4 *m, float x, float y, float z);
extern void MatrixMul__FP7MATRIX417MatrixOpScaleEnumPC7MATRIX4fff(MATRIX4 *out, int op, const MATRIX4 *m, float x, float y, float z);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void MOVERMOBY_SetMoverMoby__FP9MoverMobyP4Moby(MoverMoby *mover, Moby *moby);
extern void RIBBON_MoveEndpoint__FP24RIBBON_Linear2DFlatGroupPC20RIBBON_Linear2DPointfb(RIBBON_Linear2DFlatGroup *group, const RIBBON_Linear2DPoint *point, float distance, int force);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsTransformed__FUi(unsigned int id);
extern void DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int texture, float width, float height, unsigned int color, float angle, int blend);

static __inline__ void Vec3_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Vec3_Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Vec3_AddAssign(VEC3 *out, const VEC3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ void Vec3_AddScaledAssign(VEC3 *out, const VEC3 *in, float scale)
{
    float x = in->x * scale;
    float y = in->y * scale;
    float z = in->z * scale;

    out->x += x;
    out->y += y;
    out->z += z;
}

static __inline__ void Vec3_Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ float Vec3_LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Stores the unit vector and returns the old length. */
static __inline__ float Vec3_Normalize(VEC3 *out, const VEC3 *in)
{
    float length = sqrtf(Vec3_LengthSquared(in));
    float scale;

    scale = 1.0f / length;
    Vec3_Scale(out, in, scale);
    return length;
}

static __inline__ void Vec3_NormalizeSafe(VEC3 *out, const VEC3 *in)
{
    float lengthSquared = Vec3_LengthSquared(in);

    if (!(lengthSquared < 9.53674316e-07f)) {
        float length = sqrtf(lengthSquared);
        float scale;

        scale = 1.0f / length;
        Vec3_Scale(out, in, scale);
    }
}

static __inline__ void Matrix4_Copy(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

/* Builds the axes for a given up vector, turned towards an old orientation. */
static __inline__ void Matrix3_LookUp(MATRIX3 *out, const VEC3 *up, const VEC3 *fwd, const VEC3 *right)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(&out->row[0], &out->row[2], up, fwd, right);
    Vec3_Copy(&out->row[1], up);
}

static __inline__ void Matrix3_FromScaled(MATRIX3 *out, const MATRIX4 *in, float scale)
{
    MatrixMul__FP7MATRIX317MatrixOpScaleEnumPC7MATRIX4fff(out, 0, in, scale, scale, scale);
}

static __inline__ int CollideRay(float *distance, CollSurfaceInfo *hit, const VEC3 *origin, const VEC3 *dir, float length)
{
    return MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(distance, hit, origin, dir, length, 0x28, 0, 0, 0);
}

static __inline__ unsigned char IsMobyHit(int type)
{
    return type == 2;
}

static __inline__ int CanStick(const CollSurfaceInfo *hit)
{
    return !IsMobyHit(hit->type) || hit->moby->type->category != 1;
}

static __inline__ void Vec2_FromVec3(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ void Vec3_SetHorizontal(VEC3 *out, const VEC2 *in)
{
    out->x = in->x;
    out->z = in->y;
}

static __inline__ void Vec2_Scale(VEC2 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
}

static __inline__ float Vec2_Length(float x, float y)
{
    return sqrtf(x * x + y * y);
}

/* Moves a point towards its goal like a critically damped spring. */
static __inline__ void Vec2_DampedSpring(VEC2 *pos, float *speed, const VEC2 *goal, float strength, float damping)
{
    float goalX = goal->x;
    float goalY = goal->y;
    float dx = pos->x - goalX;
    float dy = pos->y - goalY;
    float distance = Vec2_Length(dx, dy);
    float step = (*speed + distance * strength) * damping;
    float left = step + distance * damping;

    *speed = step - left * strength;
    if (left <= 0.0f) {
        *speed = 0.0f;
        pos->x = goalX;
        pos->y = goalY;
    } else {
        float ratio;

        ratio = left / distance;
        pos->x = goalX + dx * ratio;
        pos->y = goalY + dy * ratio;
    }
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159274f) {
        angle -= 6.28318548f;
    } else if (angle < -3.14159274f) {
        angle += 6.28318548f;
    }
    return angle;
}

static __inline__ void PlaySound(const SoundParams *params, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(params->unk_00, params->unk_04, params->unk_08, params->unk_0C, pos, params->sound, params->flag);
}

static __inline__ void SteerToTarget(CuffLinkBombState *state, const VEC3 *pos)
{
    VEC2 goal;
    VEC2 current;
    const Moby *target = state->target;
    float rate;

    goal.x = target->pos.x - pos->x;
    goal.y = target->pos.z - pos->z;
    rate = 1.0f / state->timeToTarget;
    Vec2_Scale(&goal, rate);
    Vec2_FromVec3(&current, &state->velocity);
    Vec2_DampedSpring(&current, &state->springSpeed, &goal, 45.0f * (1.0f / 25.0f), 0.223130003f);
    Vec3_SetHorizontal(&state->velocity, &current);
    state->timeToTarget -= 1.0f;
}

void CuffLinkBomb_UpdateLaunch__FP4Moby(Moby *self)
{
    CuffLinkBombState *state = self->state;

    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    if (!state->delayed && !(CONTROLLER_GetButtonsDown__FUi(2) & 0x40)
        && (pGV->unk_42 == 0 || !(CONTROLLER_GetButtonsDown__FUi(2) & 0x200))) {
        self->phase = 0;
    }

    if (state->target != 0) {
        SteerToTarget(state, &self->pos);
    }

    {
        VEC3 dir;
        CollSurfaceInfo hit;
        float distance;
        float length;

        length = Vec3_Normalize(&dir, &state->velocity);
        if (CollideRay(&distance, &hit, &self->pos, &dir, length)) {
            unsigned char sticks;

            Vec3_AddScaledAssign(&self->pos, &dir, distance);
            PlaySound(&D_L01_002ABAF0, &self->pos);
            if (!state->delayed && (self->phase == 0 || self->timer + 12.0f >= 250.0f)) {
                CuffLinkBomb_Explode__FP4MobyPC4VEC3(self, &state->blastPos);
                return;
            }

            sticks = CanStick(&hit);
            if (sticks) {
                MATRIX3 basis;

                self->mode = 1;
                self->timer = 375.0f;
                if (state->hasOrientation) {
                    Quat_ConvertFromMatrix__FP4QUATPC7MATRIX4(&state->targetRotation, &state->blastMatrix);
                } else {
                    Matrix3_LookUp(&basis, &hit.normal, &self->fwd, &self->right);
                    Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&state->targetRotation, &basis);
                }
                Matrix3_FromScaled(&basis, (MATRIX4 *)self, 1.0f / state->scale);
                Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&state->rotation, &basis);
                state->rotationSpeed = 0.0f;
                self->flags &= ~0x800;
                if (hit.type == 2) {
                    if (state->hasOrientation) {
                        Matrix4_Copy((MATRIX4 *)self, &state->blastMatrix);
                    } else {
                        MATRIX3 surface;

                        Matrix3_LookUp(&surface, &hit.normal, &self->fwd, &self->right);
                        VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3((MATRIX4 *)self, &surface);
                    }
                    MatrixMul__FP7MATRIX417MatrixOpScaleEnumPC7MATRIX4fff((MATRIX4 *)self, 0, (MATRIX4 *)self, state->scale, state->scale, state->scale);
                    MOVERMOBY_SetMoverMoby__FP9MoverMobyP4Moby(&state->mover, hit.moby);
                    state->mover.ground = hit.moby;
                }
            } else {
                CuffLinkBomb_HitEnemy__FP4MobyT0(self, hit.moby);
            }
        } else {
            RIBBON_Linear2DPoint point;
            GadgetData *data;
            float scale;
            float maxScale;

            Vec3_AddAssign(&self->pos, &state->velocity);
            Vec3_NormalizeSafe(&self->up, &state->velocity);
            Vec3_Negate(&self->up);
            VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(&self->right, &self->fwd, &self->up);

            Vec3_Copy(&point.pos, &self->pos);
            Vec3_Copy(&point.dir, &self->fwd);
            point.alpha = 1.0f;
            RIBBON_MoveEndpoint__FP24RIBBON_Linear2DFlatGroupPC20RIBBON_Linear2DPointfb(&state->ribbons, &point, 0.0400000028f, 0);

            state->velocity.y -= D_L01_002A7228;
            scale = state->scale + 1.0f / 50.0f;
            maxScale = 0.5f;
            state->scale = *Min(&scale, &maxScale);
            MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, (MATRIX4 *)self, state->scale, state->scale, state->scale);
            state->angle = WrapAngle(state->angle + 3.14159274f * (1.0f / 25.0f));

            data = GADGET_GetData__FUi(12);
            if (!GADGET_IsTransformed__FUi(12)) {
                DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(&self->pos, D_L01_003B1D2C, 0.5f, 0.5f, D_L01_002AB968[data->skin], state->angle, 0);
            } else {
                DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(&self->pos, D_L01_003B1D30, 0.5f, 0.5f, D_L01_002AB968[data->skin], state->angle, 0);
            }
        }
    }
}
