/* UpdateSubstates__9LedgeGrab -- 2232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the current substate of the ledge grab (climbing on, hanging, moving
 * sideways, pulling up, jumping off) and chooses the next one, then keeps the
 * player clear of the wall and moves him along the ledge.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct LineSegment {
    VEC3 start;                         /* 0x00 */
    VEC3 end;                           /* 0x0C */
    VEC3 delta;                         /* 0x18 */
} LineSegment;

typedef struct CollSurfaceInfo {
    char pad_00[0x14];
    int type;                           /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

typedef struct Sphere {
    VEC3 center;                        /* 0x00 */
    float radius;                       /* 0x0C */
} Sphere;

typedef struct Moby {
    char pad_00[0x48];
    char *mixer;                        /* 0x48 */
} Moby;

typedef struct PlayerControl {
    VEC3 dir;                           /* 0x00 */
    float field_0C;
    float strength;                     /* 0x10 */
    int field_14;
    unsigned int buttons;               /* 0x18 */
} PlayerControl;

typedef struct PLAYER {
    VEC3 right;                         /* 0x000 */
    char pad_00C[0x14];
    VEC3 up;                            /* 0x020 */
    char pad_02C[0x4];
    VEC3 pos;                           /* 0x030 */
    char pad_03C[0x44];
    PlayerControl control;              /* 0x080 */
    char pad_09C[0x14];
    float verticalSpeed;                /* 0x0B0 */
    char pad_0B4[0x44];
    VEC4 rotation;                      /* 0x0F8 */
    VEC4 targetRotation;                /* 0x108 */
    char pad_118[0x20];
    float field_138;                    /* 0x138 */
    char pad_13C[0x28];
    float field_164;                    /* 0x164 */
    char pad_168[0x84];
    VEC3 bodyUp;                        /* 0x1EC */
    char pad_1F8[0x68];
    Moby *moby;                         /* 0x260 */
} PLAYER;

typedef struct LedgeGrabConfig {
    char pad_00[0x1C];
    float jumpGravity;                  /* 0x1C */
    float jumpMoveSpeed;                /* 0x20 */
    char pad_24[0x1C];
    float moveStartTime;                /* 0x40 */
    float moveEndTime;                  /* 0x44 */
    float moveSpeed;                    /* 0x48 */
    float sphereHeight;                 /* 0x4C */
    float sphereRadius;                 /* 0x50 */
    float sphereBack;                   /* 0x54 */
} LedgeGrabConfig;

typedef struct LedgeGrabData {
    VEC3 startRotation;                 /* 0x00 */
    float field_0C;
    int substate;                       /* 0x10 */
    int nextSubstate;                   /* 0x14 */
    float startHeight;                  /* 0x18 */
    float endHeight;                    /* 0x1C */
    float duration;                     /* 0x20 */
    float time;                         /* 0x24 */
    float speed;                        /* 0x28 */
    float targetSpeed;                  /* 0x2C */
    float acceleration;                 /* 0x30 */
    float accel;                        /* 0x34 */
    float decel;                        /* 0x38 */
    float maxSpeed;                     /* 0x3C */
} LedgeGrabData;

typedef struct LedgeGrabContext {
    char pad_00[0xC];
    LedgeGrabData *data;                /* 0x0C */
    PLAYER *player;                     /* 0x10 */
} LedgeGrabContext;

typedef struct LedgeGrab {
    char pad_00[0x4];
    LedgeGrabContext *context;          /* 0x04 */
    char pad_08[0x4];
    VEC3 wallDir;                       /* 0x0C */
    VEC3 sideDir;                       /* 0x18 */
    char pad_24[0x4];
    float approachSpeed;                /* 0x28 */
    char pad_2C[0xC];
    LedgeGrabConfig *config;            /* 0x38 */
} LedgeGrab;

extern float D_L01_002D7CC4;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int CheckPadActions__9LedgeGrabUi(LedgeGrab *self, unsigned int buttons);
extern void CalcLedgeEndPos__9LedgeGrabbP4VEC3(LedgeGrab *self, int left, VEC3 *pos);
extern void CalcLedgeSidePos__9LedgeGrabbP4VEC3T2(LedgeGrab *self, int left, VEC3 *start, VEC3 *end);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int ANIM_IsBlending__FPC10ANIM_Mixer(char *mixer);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *distance, CollSurfaceInfo *info, const VEC3 *pos, float minHeight, int mask, int flags);
extern int MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(
    const LineSegment *segment, float *fraction, CollSurfaceInfo *info);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *hit, CollSurfaceInfo *info, const VEC3 *center, float radius, int mask,
    int arg5, int arg6, unsigned int arg7, int arg8);
extern void PLAYER_GainDampControlDirStr__FP6PLAYER(PLAYER *player);
extern void PLAYER_UpdateMovement__FP6PLAYER(PLAYER *player);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel,
                                      float decel, float maxSpeed);

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float scale = length / Length(v);

    Scale(v, v, scale);
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void MoveToWall(LedgeGrab *self, PLAYER *player)
{
    VEC3 step;

    Scale(&step, &self->wallDir, self->approachSpeed);
    Add(&player->pos, &step);
}

void UpdateSubstates__9LedgeGrab(LedgeGrab *self)
{
    LedgeGrabData *data = self->context->data;
    PLAYER *player = self->context->player;
    PlayerControl *control = &player->control;

    data->targetSpeed = 0.0f;

    switch (data->substate) {
    case 1: {
        VEC4 *rotation;
        float t;

        if (data->time < data->duration) {
            MoveToWall(self, player);
        }
        data->time += 1.0f;
        t = data->time / data->duration;
        if (t > 1.0f) {
            t = 1.0f;
        }
        player->pos.y = (data->endHeight - data->startHeight) * t + data->startHeight;
        rotation = &player->rotation;
        rotation->x = (self->wallDir.x - data->startRotation.x) * t + data->startRotation.x;
        rotation->y = (self->wallDir.y - data->startRotation.y) * t + data->startRotation.y;
        rotation->z = (self->wallDir.z - data->startRotation.z) * t + data->startRotation.z;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
            player->pos.y = data->endHeight;
            data->nextSubstate = 2;
            CopyVec4(&player->targetRotation, rotation);
        }
        if (t < 1.0f) {
            break;
        }
    }
    /* fall through */
    case 2: {
        float side;

        if (CheckPadActions__9LedgeGrabUi(self, control->buttons)) {
            break;
        }
        if (player->control.strength <= 0.00001f) {
            break;
        }
        side = Dot(&player->control.dir, &player->right);
        if (fabsf(side) <= 0.3f) {
            break;
        }
        if (side < 0.0f) {
            data->nextSubstate = 3;
        } else if (side > 0.0f) {
            data->nextSubstate = 4;
        }
        if (data->nextSubstate != 2) {
            VEC3 pos;
            CollSurfaceInfo info;
            float distance;
            unsigned char hit;

            CalcLedgeEndPos__9LedgeGrabbP4VEC3(self, side < 0.0f, &pos);
            pos.y += 0.05f;
            hit = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                &distance, &info, &pos, pos.y - D_L01_002D7CC4, 0x78, 0);
            if (!hit || distance > 0.15f) {
                data->nextSubstate = 2;
            }
        }
        break;
    }
    case 3:
    case 4: {
        float side;
        float time;

        if (!CheckPadActions__9LedgeGrabUi(self, control->buttons)) {
            VEC3 pos;
            CollSurfaceInfo info;
            LineSegment segment;
            float distance;
            float fraction;
            unsigned char hit;

            if (player->control.strength <= 0.00001f) {
                data->nextSubstate = 2;
                break;
            }
            side = Dot(&player->control.dir, &player->right);
            if (fabsf(side) <= 0.3f || (data->substate == 3 && side >= 0.0f) ||
                (data->substate == 4 && side <= 0.0f)) {
                data->nextSubstate = 2;
                break;
            }
            CalcLedgeEndPos__9LedgeGrabbP4VEC3(self, data->substate == 3, &pos);
            pos.y += 0.05f;
            hit = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                &distance, &info, &pos, pos.y - D_L01_002D7CC4, 0x78, 0);
            if (!hit || distance > 0.15f) {
                data->nextSubstate = 2;
                break;
            }
            CalcLedgeSidePos__9LedgeGrabbP4VEC3T2(self, data->substate == 3, &segment.start, &segment.end);
            Subtract(&segment.delta, &segment.end, &segment.start);
            if (MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(&segment, &fraction, 0)) {
                VEC3 push;
                float length;

                Subtract(&push, &segment.start, &segment.end);
                length = Length(&push);
                SetLength(&push, length - length * fraction);
                Add(&player->pos, &push);
            }
            time = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);
            if (time > self->config->moveStartTime && time < self->config->moveEndTime) {
                if (data->substate == 3) {
                    data->targetSpeed = -self->config->moveSpeed;
                } else {
                    data->targetSpeed = self->config->moveSpeed;
                }
            }
        }
        break;
    }
    case 5:
        if (ANIM_IsBlending__FPC10ANIM_Mixer(player->moby->mixer)) {
            break;
        }
        if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) > 1.0f / 15.0f) {
            data->nextSubstate = 6;
        }
        break;
    case 6:
        player->verticalSpeed += self->config->jumpGravity;
        player->field_164 = player->control.strength;
        player->field_138 = self->config->jumpMoveSpeed;
        PLAYER_GainDampControlDirStr__FP6PLAYER(player);
        PLAYER_UpdateMovement__FP6PLAYER(player);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1) || player->verticalSpeed < 0.0f) {
            data->nextSubstate = 7;
        }
        return;
    }

    {
        Sphere sphere;
        VEC3 up;
        VEC3 back;
        VEC3 hit;
        CollSurfaceInfo info;
        VEC3 step;
        float distance;

        CopyVec3(&sphere.center, &player->pos);
        Scale(&up, &player->bodyUp, self->config->sphereHeight);
        Add(&sphere.center, &up);
        sphere.radius = self->config->sphereRadius;
        Scale(&back, &player->up, -self->config->sphereBack);
        Add(&sphere.center, &back);
        distance = MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
            &hit, &info, &sphere.center, sphere.radius, 0x68, 0, 0, 0, 1);
        if (fabsf(distance - sphere.radius) > 0.0001f && info.type == 2) {
            data->nextSubstate = 7;
            player->verticalSpeed = 0.0f;
        }
        GU_AccelDescel__FPffT0fff(&data->speed, data->targetSpeed, &data->acceleration, data->accel,
                                  data->decel, data->maxSpeed);
        Scale(&step, &self->sideDir, data->speed);
        Add(&player->pos, &step);
    }
}
