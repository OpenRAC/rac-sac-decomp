/* Update__20ChuuninStealthAppearf -- 1144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a hidden ninja appear once its group has been called: it is put in front of the camera, one
 * and a half to three and a half units from the player and up to two units to the side, moved to a
 * place it can stand on and turned to the player. Then it becomes visible and its waiting state is
 * activated. When the camera looks straight up or down the offset is never set, and the retail
 * code adds it all the same. The fourth components of the right and forward axes are cleared
 * twice.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct ChuuninGroup {
    char pad_00[0x45];
    unsigned char state;                    /* 0x45 */
} ChuuninGroup;

typedef struct Navigate {
    char pad_00[0x38];
    ChuuninGroup *group;                    /* 0x38 */
} Navigate;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x14];
    Navigate *params;                       /* 0x54 */
    char pad_58[0x0C];
    int flags;                              /* 0x64 */
} Moby;

typedef struct IdleData {
    unsigned char activated;                /* 0x00 */
} IdleData;

typedef struct StateMachine {
    char pad_00[0x0C];
    IdleData *data;                         /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct ChuuninStealthAppear {
    int field_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} ChuuninStealthAppear;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const VEC3 G_UpVector;
extern int rand(void);
extern float sqrtf(float x);
extern const MATRIX4 *GAMETARGET_GetTargetMatrix__Fv(void);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void Update__18BasicActivatedIdlef(ChuuninStealthAppear *self, float dt);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * ((float)rand() * 4.65661287e-10f);
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float length2;
    float inv;

    length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (length2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(length2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* The direction of a vector on the ground, made as long as asked. */
static __inline__ void GroundDirection(VEC2 *out, const VEC4 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(scale);
    out->x = scale * v->x;
    out->y = scale * v->z;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

/* Turns an upright matrix so that it faces a point. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    m->forward.w = 0.0f;
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
}

/* Moves a point over the ground by an offset. */
static __inline__ void AddGround(VEC4 *out, const VEC4 *base, const VEC2 *offset)
{
    out->x = base->x + offset->x;
    out->z = base->z + offset->y;
}

/* Moves a point over the ground along a direction. */
static __inline__ void AddGroundScaled(VEC4 *out, const VEC4 *direction, float scale)
{
    out->x += direction->x * scale;
    out->z += direction->z * scale;
}

void Update__20ChuuninStealthAppearf(ChuuninStealthAppear *self, float dt)
{
    Moby *moby = self->machine->moby;
    Navigate *nav = moby->params;

    if (nav->group->state == 1 && self->machine->data->activated == 0) {
        const MATRIX4 *target = GAMETARGET_GetTargetMatrix__Fv();
        const MATRIX4 *camera = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;

        if (target != 0 && camera != 0) {
            VEC2 offset;

            GroundDirection(&offset, &camera->forward, RandomRange(1.5f, 3.5f));
            AddGround(&moby->matrix.pos, &target->pos, &offset);
            AddGroundScaled(&moby->matrix.pos, &camera->right, RandomRange(-2.0f, 2.0f));
            Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, &moby->matrix.pos, 0, 0);
            LookAt(&moby->matrix, &target->pos, &G_UpVector);
            SetAffine(&moby->matrix);
            moby->flags &= ~0x20;
            MOBY_Moved__FP4Moby(moby);
        }
        moby->flags &= ~0x400;
        self->machine->data->activated = 1;
    }
    Update__18BasicActivatedIdlef(self, dt);
}
