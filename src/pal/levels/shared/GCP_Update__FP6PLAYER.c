/* GCP_Update__FP6PLAYER -- 1008 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one frame of the giant Clank player: input, state machine, motion,
 * collision, a copy of the moby's matrix, the moby's place in the dynamic
 * world grid, HUD and weapons. The moby is unscaled while this runs.
 *
 * Adapted from rac-sac-decomp src/levels/23_qwark/PirateShared_Moved__FP4Moby.c
 * (the world grid part).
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

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;
    int unk_10;
    int unk_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x1F];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xB];
    unsigned char gridIndex;                    /* 0x0F */
    Moby *moby;                                 /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

struct PLAYER;

typedef struct GCP_StateVtbl {
    char pad_00[0x28];
    short updateDelta;              /* 0x28 */
    short updateIndex;              /* 0x2A */
    int (*update)(void *self, struct PLAYER *player);               /* 0x2C */
    short postMotionUpdateDelta;    /* 0x30 */
    short postMotionUpdateIndex;    /* 0x32 */
    void (*postMotionUpdate)(void *self, struct PLAYER *player);    /* 0x34 */
} GCP_StateVtbl;

typedef struct GCP_State {
    const GCP_StateVtbl *vtbl;
} GCP_State;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x4];
    int flags;                      /* 0x268 */
    char pad_26C[0x828];
    WorldGridTransientLink link;    /* 0xA94 */
    char pad_AAC[0x34];
    float hurtTimer;                /* 0xAE0 */
    char pad_AE4[0x4];
    float scale;                    /* 0xAE8 */
    unsigned char dashing;          /* 0xAEC */
    unsigned char canAlwaysFire;    /* 0xAED */
    unsigned char collides;         /* 0xAEE */
    char pad_AEF[0x5];
    GCP_State *state;               /* 0xAF4 */
    char pad_AF8[0x38];
    unsigned char stateLocked;      /* 0xB30 */
    char pad_B31[0x67];
    VEC3 displacement;              /* 0xB98 */
    char pad_BA4[0x24];
    StateMachine machine;           /* 0xBC8 */
    char pad_BDC[0x50];
    unsigned int soundHandle;       /* 0xC2C */
} PLAYER;

extern const VEC3 G_ZeroVector;
extern SOUND_ASSET_HANDLE G_gcpSoundHandle[];
extern WorldGrid G_dynaGrid[];

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int frames);
extern void GCP_AnimPreUpdate__FP16GiantClankPlayer(PLAYER *self);
extern void GCP_ReadControl__FP16GiantClankPlayer(PLAYER *self);
extern void Update__12StateMachinef(StateMachine *machine, float step);
extern void GCP_SetState__FP16GiantClankPlayer11GCP_StateID(PLAYER *self, int state);
extern void GCP_RefreshCameraProperties__FP4Mobyb(Moby *moby, int cut);
extern void GCP_MotionUpdate__FP16GiantClankPlayer(PLAYER *self);
extern void GCP_CollideBody__FP16GiantClankPlayer(PLAYER *self);
extern void GCP_CollideGround__FP16GiantClankPlayer(PLAYER *self);
extern void GCP_AnimPostUpdate__FP16GiantClankPlayer(PLAYER *self);
extern void GCP_UpdateHud__FP16GiantClankPlayer(PLAYER *self);
extern void WEAPON_Update__FP6PLAYERf(PLAYER *self, float step);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void ScaleMatrix(MATRIX4 *m, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, m, scale, scale, scale);
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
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

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int index)
{
    Unlink(link);
    link->gridIndex = index;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[index], link, min, max, attributes);
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float x = max->x - min->x;
    float z = max->z - min->z;

    if (x > 8.0f || z > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int common = moby->flags & 0x1420;
    unsigned int plain = common | 1;
    unsigned int attributes = common | 0x81;
    int bit;

    if (form->unk_0C == 0) {
        attributes = plain;
    }
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->unk_4B == 1) {
        attributes |= 0x800;
    }
    bit = (moby->flags >> 3) & 1;
    if (bit != 0) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void UpdateLink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->moby)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    } else {
        Unlink(link);
    }
}

void GCP_Update__FP6PLAYER(PLAYER *self)
{
    Moby *moby = self->moby;
    int i;

    ScaleMatrix(&moby->matrix, 1.0f / self->scale);
    if (!SOUND_IsHandleValid__FUi(self->soundHandle)) {
        self->soundHandle = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self->moby, G_gcpSoundHandle, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    self->flags &= ~1;
    self->dashing = 0;
    self->canAlwaysFire = 0;
    self->collides = 1;
    SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
    CopyVec3(&self->displacement, &G_ZeroVector);
    GCP_AnimPreUpdate__FP16GiantClankPlayer(self);
    GCP_ReadControl__FP16GiantClankPlayer(self);
    Update__12StateMachinef(&self->machine, 1.0f / 50.0f);
    self->stateLocked = 0;
    for (i = 0; i < 2; i++) {
        int next = self->state->vtbl->update((char *)self->state + self->state->vtbl->updateDelta, self);

        if (next == -1) {
            break;
        }
        GCP_SetState__FP16GiantClankPlayer11GCP_StateID(self, next);
        if (self->stateLocked) {
            break;
        }
    }
    if (self->hurtTimer > 0.0f) {
        self->hurtTimer -= 1.0f;
    }
    GCP_RefreshCameraProperties__FP4Mobyb(moby, 0);
    GCP_MotionUpdate__FP16GiantClankPlayer(self);
    self->state->vtbl->postMotionUpdate((char *)self->state + self->state->vtbl->postMotionUpdateDelta, self);
    if (self->collides) {
        GCP_CollideBody__FP16GiantClankPlayer(self);
        GCP_CollideGround__FP16GiantClankPlayer(self);
    }
    CopyMatrix(&self->matrix, &moby->matrix);
    UpdateLink(&self->link, GetCollisionAttributes(moby) | 0x50);
    GCP_AnimPostUpdate__FP16GiantClankPlayer(self);
    GCP_UpdateHud__FP16GiantClankPlayer(self);
    WEAPON_Update__FP6PLAYERf(self, 1.0f / 25.0f);
    ScaleMatrix(&self->moby->matrix, self->scale);
}
