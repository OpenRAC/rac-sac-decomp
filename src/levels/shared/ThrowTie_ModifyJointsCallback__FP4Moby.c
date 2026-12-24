/* ThrowTie_ModifyJointsCallback__FP4Moby -- 1316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the tie in the player's hand while it is held or caught, then spins its visible
 * blades and enlarges them with the distance to the player. The bone matrix it fetches for
 * every blade is not used, as in the original.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct ANIM_Manipulator {
    unsigned char enabled;          /* 0x00 */
    char pad_01[0x13];
    VEC4 rotation;                  /* 0x14 */
    VEC3 scale;                     /* 0x24 */
    unsigned int flags;             /* 0x30 */
} ANIM_Manipulator;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x378];
    const MATRIX4 *handMatrix;      /* 0x3B4 */
} PLAYER;

typedef struct ThrowTieContent {
    PLAYER *owner;                  /* 0x000 */
    char pad_004[0x38];
    ANIM_Manipulator bladeJoints[3]; /* 0x03C */
    char pad_0D8[0xFC];
    float spin;                     /* 0x1D4 */
} ThrowTieContent;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x05];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    ThrowTieContent *content;       /* 0x58 */
} Moby;

extern const VEC3 D_L01_002AE348;       /* offset in the hand */
extern const VEC3 D_L01_002AE368;       /* offset in the hand when caught */
extern const unsigned int D_L01_002AE498[3]; /* blade joint numbers */

extern float cosf(float x);
extern float sqrtf(float x);
extern int CLANK_IsCatchingThrowTie__FP6PLAYER(PLAYER *player);
extern void ThrowTie_ShowBlade__FP15ThrowTieContent14ThrowTieBladesb(ThrowTieContent *content,
                                                                     int blade, int show);
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out,
                                                    unsigned int bone);

static __inline__ void CopyMatrix(MATRIX4 *to, const MATRIX4 *from)
{
    to->row[2].x = from->row[2].x;
    to->row[2].y = from->row[2].y;
    to->row[2].z = from->row[2].z;
    to->row[2].w = from->row[2].w;
    to->row[0].x = from->row[0].x;
    to->row[0].y = from->row[0].y;
    to->row[0].z = from->row[0].z;
    to->row[0].w = from->row[0].w;
    to->row[1].x = from->row[1].x;
    to->row[1].y = from->row[1].y;
    to->row[1].z = from->row[1].z;
    to->row[1].w = from->row[1].w;
    to->row[3].x = from->row[3].x;
    to->row[3].y = from->row[3].y;
    to->row[3].z = from->row[3].z;
    to->row[3].w = from->row[3].w;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Translate(MATRIX4 *m, const VEC3 *offset)
{
    AddScaled((VEC3 *)&m->row[3], (const VEC3 *)&m->row[0], offset->x);
    AddScaled((VEC3 *)&m->row[3], (const VEC3 *)&m->row[1], offset->y);
    AddScaled((VEC3 *)&m->row[3], (const VEC3 *)&m->row[2], offset->z);
}

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ int IsNear(float a, float b, float epsilon)
{
    return __builtin_fabsf(a - b) <= epsilon;
}

static __inline__ int IsNearZero(float a, float epsilon)
{
    return __builtin_fabsf(a) <= epsilon;
}

static __inline__ void SetRotationZ(VEC4 *q, float angle)
{
    float half = angle * 0.5f;
    float c = cosf(half);
    float s = sqrtf(1.0f - c * c);

    if (half < 0.0f) {
        s = -s;
    }
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = s;
    q->w = c;
}

static __inline__ void SetScale(ANIM_Manipulator *joint, float scale)
{
    if (joint->flags & 4) {
        joint->scale.x = joint->scale.y = joint->scale.z = scale;
    }
}

void ThrowTie_ModifyJointsCallback__FP4Moby(Moby *self)
{
    ThrowTieContent *content = self->content;
    PLAYER *player = content->owner;
    float distance;
    float scale;
    unsigned int i;

    if (player->handMatrix != 0) {
        if (self->mode == 3) {
            if (CLANK_IsCatchingThrowTie__FP6PLAYER(player) == 2) {
                CopyMatrix(&self->matrix, player->handMatrix);
                Translate(&self->matrix, &D_L01_002AE368);
            } else {
                ThrowTie_ShowBlade__FP15ThrowTieContent14ThrowTieBladesb(content, 1, 1);
                ThrowTie_ShowBlade__FP15ThrowTieContent14ThrowTieBladesb(content, 0, 1);
            }
        } else if (self->mode < 2) {
            CopyMatrix(&self->matrix, player->handMatrix);
            Translate(&self->matrix, &D_L01_002AE348);
            ThrowTie_ShowBlade__FP15ThrowTieContent14ThrowTieBladesb(content, 0, 0);
        }
    }
    distance = DistanceSquaredXZ(&player->pos, (const VEC3 *)&self->matrix.row[3]) / 100.0f;
    if (distance > 1.0f) {
        distance = 1.0f;
    }
    scale = distance * 1.5f + 1.0f;
    for (i = 0; i < 3; i++) {
        ANIM_Manipulator *joint = &content->bladeJoints[i];
        MATRIX4 bone;
        const unsigned int *number = &D_L01_002AE498[i];

        MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(self, &bone, *number);
        if (joint->enabled) {
            joint->flags |= 1;
            SetRotationZ(&joint->rotation, content->spin);
            if (!(unsigned char)IsNear(scale, 1.0f, 0.00001f) && !(unsigned char)IsNearZero(joint->scale.x, 0.001f)) {
                SetScale(joint, scale);
            }
        }
    }
}
