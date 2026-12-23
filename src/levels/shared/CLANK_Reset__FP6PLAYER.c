/* CLANK_Reset__FP6PLAYER -- 880 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts Clank back into his starting condition: clears the state of his moves and sets up the
 * inverse kinematics of both legs.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 {
    VEC3 left; float leftW;
    VEC3 up; float upW;
    VEC3 at; float atW;
    VEC3 pos; float posW;
} MATRIX4;

struct PLAYER;
struct Moby;

typedef struct MobySub {
    char pad_00[0xB0];
    void *(*getHeroJoints)(struct Moby *moby);  /* 0xB0 */
    int unk_B4;
    struct PLAYER *player;          /* 0xB8 */
} MobySub;

typedef struct Moby {
    char pad_00[0x48];
    MobySub *sub;                   /* 0x48 */
} Moby;

typedef struct IKLEG_Params {
    int side;                       /* 0x00 */
    unsigned int hipJoint;          /* 0x04 */
    unsigned int kneeJoint;         /* 0x08 */
    unsigned int ankleJoint;        /* 0x0C */
    VEC3 hipAxis;                   /* 0x10 */
    VEC3 kneeAxis;                  /* 0x1C */
    VEC3 ankleAxis;                 /* 0x28 */
    float unk_34;
    float unk_38;
    float unk_3C;
    float unk_40;
    float unk_44;
    float unk_48;
    VEC3 footAxis;                  /* 0x4C */
} IKLEG_Params;

typedef struct IKLEG_State {
    IKLEG_Params params;            /* 0x000 */
    char pad_58[0x134];
} IKLEG_State;

typedef struct HitRecord {
    char pad_00[0x10];
    int active;                     /* 0x10 */
    int unk_14;
} HitRecord;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x514];
    IKLEG_State leg[2];             /* 0x778 */
    unsigned char adjustHeight;     /* 0xA90 */
    char pad_A91[0x1F];
    const void *unk_AB0;            /* 0xAB0 */
    char pad_AB4[0x4D4];
    MATRIX4 startMatrix;            /* 0xF88 */
    VEC3 startDir;                  /* 0xFC8 */
    unsigned char turnPhase;        /* 0xFD4 */
    char pad_FD5[0xB];
    unsigned char unk_FE0;          /* 0xFE0 */
    unsigned char unk_FE1;          /* 0xFE1 */
    char pad_FE2[0x36];
    int unk_1018;                   /* 0x1018 */
    HitRecord hits[10];             /* 0x101C */
    float unk_110C;                 /* 0x110C */
    float unk_1110;                 /* 0x1110 */
    unsigned char unk_1114;         /* 0x1114 */
    unsigned char unk_1115;         /* 0x1115 */
    char pad_1116[0x36];
    float unk_114C;                 /* 0x114C */
    float unk_1150;                 /* 0x1150 */
    char pad_1154[0x68];
    int unk_11BC;                   /* 0x11BC */
    char pad_11C0[0x20];
    int unk_11E0;                   /* 0x11E0 */
    char pad_11E4[0x8];
    int unk_11EC;                   /* 0x11EC */
    unsigned int flag0 : 1;         /* 0x11F0 */
    unsigned int flag1 : 1;
    unsigned int flag2 : 1;
    char pad_11F1;
    unsigned char unk_11F2;         /* 0x11F2 */
    unsigned char unk_11F3;         /* 0x11F3 */
    unsigned char unk_11F4;         /* 0x11F4 */
    int unk_11F8;                   /* 0x11F8 */
    int unk_11FC;                   /* 0x11FC */
    int unk_1200;                   /* 0x1200 */
} PLAYER;

extern const MATRIX4 g_identityMatrix;
extern const VEC3 g_zeroVec3;
extern const char D_L01_002AB458[];

extern void *CLANK_GetHeroJoints__FP4Moby(Moby *moby);
extern void VEC_SetVec3__FP4VEC3fff(VEC3 *out, float x, float y, float z);
extern void IKLEG_Init__FP11IKLEG_StateP12IKLEG_Params(IKLEG_State *state, IKLEG_Params *params);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Matrix4Copy(MATRIX4 *out, const MATRIX4 *in)
{
    out->at.x = in->at.x;
    out->at.y = in->at.y;
    out->at.z = in->at.z;
    out->atW = in->atW;
    out->left.x = in->left.x;
    out->left.y = in->left.y;
    out->left.z = in->left.z;
    out->leftW = in->leftW;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->upW = in->upW;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->posW = in->posW;
}

void CLANK_Reset__FP6PLAYER(PLAYER *self)
{
    IKLEG_Params params;
    int i;

    self->unk_11E0 = 0;
    self->unk_11EC = 0;
    self->unk_11BC = 0;
    self->unk_11F8 = 0;
    self->unk_11FC = 0;
    self->flag0 = 0;
    self->flag1 = 1;
    self->flag2 = 0;
    self->unk_11F3 = 0;
    self->unk_11F4 = 0;
    Matrix4Copy(&self->startMatrix, &g_identityMatrix);
    Vec3Copy(&self->startDir, &g_zeroVec3);
    self->turnPhase = 2;
    self->moby->sub->getHeroJoints = CLANK_GetHeroJoints__FP4Moby;
    self->moby->sub->player = self;
    self->unk_FE1 = 0;
    self->unk_FE0 = 0;
    self->unk_AB0 = D_L01_002AB458;

    params.unk_44 = -50.0f;
    params.unk_48 = -10.0f;
    params.side = 53;
    params.hipJoint = 50;
    params.kneeJoint = 51;
    params.ankleJoint = 52;
    params.unk_34 = 2.0f;
    params.unk_38 = 0.0f;
    params.unk_3C = 0.75f;
    params.unk_40 = -0.3f;
    VEC_SetVec3__FP4VEC3fff(&params.hipAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&params.kneeAxis, 0.0f, 1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&params.ankleAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&params.footAxis, 0.0f, 0.0f, -1.0f);
    IKLEG_Init__FP11IKLEG_StateP12IKLEG_Params(&self->leg[0], &params);

    params.unk_44 = -50.0f;
    params.unk_48 = -10.0f;
    params.side = 57;
    params.hipJoint = 54;
    params.kneeJoint = 55;
    params.ankleJoint = 56;
    params.unk_34 = 2.0f;
    params.unk_38 = 0.0f;
    params.unk_3C = 0.75f;
    params.unk_40 = -0.3f;
    VEC_SetVec3__FP4VEC3fff(&params.hipAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&params.kneeAxis, 0.0f, 1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&params.ankleAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&params.footAxis, 0.0f, 0.0f, -1.0f);
    IKLEG_Init__FP11IKLEG_StateP12IKLEG_Params(&self->leg[1], &params);

    self->adjustHeight = 0;
    self->unk_110C = 0.3f;
    self->unk_1110 = 0.0f;
    self->unk_1114 = 0;
    self->unk_1115 = 0;
    self->unk_114C = 0.0f;
    self->unk_1150 = 0.0f;
    self->unk_1018 = 0;
    self->unk_11F2 = 0;
    self->unk_1200 = 0;
    for (i = 0; i < 10; i++)
        self->hits[i].active = 0;
}
