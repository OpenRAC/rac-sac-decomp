/* ExpatPedestrian_Update__FP4Mobyf -- 1396 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one of the expat pedestrians that shoot at the passing vehicle. While its section is not
 * in use it is hidden and taken out of the searches of the world grid. Otherwise it follows the
 * cheat that changes its form, falls when nothing holds it and blows up at the end of the fall,
 * is put on the floor once, and shoots when the player is near, ahead of it and not past it.
 * The copy of the player's position and the normalized forward direction are also stored on the
 * stack, where nothing reads them. The result of the ray to the floor is tested twice, once to
 * correct the height and once for the onMoby flag.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct MobyForm {
    char pad_00[4];
    void *geometry;                         /* 0x04 */
    char pad_08[0x2C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
} MobyType;

typedef struct ApeObjVtbl {
    char pad_00[0x48];
    short setGeometryDelta;                 /* 0x48 */
    short setGeometryIndex;                 /* 0x4A */
    void (*setGeometry)(void *self, void *geometry); /* 0x4C */
} ApeObjVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    const ApeObjVtbl *vtbl;                 /* 0x0C */
} ApeObj;

typedef struct GridEntry {
    char pad_00[8];
    unsigned short flags;                   /* 0x08 */
    char pad_0A[6];
} GridEntry;

typedef struct WorldGrid {
    char pad_00[8];
    VEC3 min;                               /* 0x08 */
    char pad_14[0x50];
    GridEntry *entries;                     /* 0x64 */
} WorldGrid;

typedef struct GridHandle {
    unsigned short index;                   /* 0x00 */
    char pad_02;
    unsigned char grid;                     /* 0x03 */
} GridHandle;

typedef struct PedestrianState {
    char pad_00[8];
    GridHandle handle;                      /* 0x08 */
    char pad_0C[0x4C];
    QUAT rotation;                          /* 0x58 */
    char pad_68[8];
    int shots;                              /* 0x70 */
    unsigned char delay;                    /* 0x74 */
    unsigned char inSection;                /* 0x75: carried by a section */
    char pad_76[2];
    VEC3 startPos;                          /* 0x78 */
    VEC3 velocity;                          /* 0x84 */
    unsigned char unk_90;                   /* 0x90 */
    char pad_91[3];
    float groundHeight;                     /* 0x94 */
    int unk_98;
    unsigned char onMoby;                   /* 0x9C: stands on something that can go away */
} PedestrianState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                           /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[5];
    ApeObj *object;                         /* 0x4C */
    char pad_50[8];
    PedestrianState *state;                 /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
    char pad_68[0x13];
    unsigned char group;                    /* 0x7B */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int unk_0C;
    void *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    int unk_18[2];
} CollSurfaceInfo;

extern WorldGrid G_dynaGrid[];
extern Moby *g_cvPMoby;
extern const QUAT D_L17_0032CDA0;
extern float sqrtf(float x);
extern int VehicleSection_IsGroupCollidable__Fi(int group);
extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern int GU_Fall__FP4VEC3fT0fii(VEC3 *position, float height, VEC3 *velocity, float gravity, int mask, int flags);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern unsigned int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void ExpatPedestrian_BlowUp__FP4Moby(Moby *self);
extern void VehicleSection_RemoveDynamicMoby__FP4Moby(Moby *moby);
extern void ExpatPedestrian_ChangeSubstate__FP4MobyUi(Moby *self, unsigned int substate);
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *group, Moby **section);

extern int MOBYCOLL_CollideDownRayWithWorldGroupMask__FPfP15CollSurfaceInfoPC4VEC3fiiUi(float *distance,
    CollSurfaceInfo *info, const VEC3 *from, float toHeight, int flags, int unk5, unsigned int groupMask);

extern int VehicleSection_ClampToFloor__FP4VEC3fT0Pi(VEC3 *pos, float height, VEC3 *normal, int *outGroup);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int ExpatPedestrian_CheckRunOver__FP4Moby(Moby *moby);
extern void ExpatPedestrian_UpdateSnipe__FP4Moby(Moby *self);

static __inline__ GridEntry *EntryAt(GridEntry *entries, unsigned int index)
{
    return &entries[index];
}

static __inline__ GridEntry *Entries(const GridHandle *handle)
{
    return G_dynaGrid[handle->grid].entries;
}

static __inline__ void IgnoreEntry(GridHandle *handle)
{
    if (handle->index != 0xFFFF) {
        GridEntry *entries = Entries(handle);

        if (entries != 0) {
            EntryAt(entries, handle->index)->flags |= 8;
        }
    }
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float s)
{
    out->x = s * in->x;
    out->y = s * in->y;
    out->z = s * in->z;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *in)
{
    Scale(out, in, 1.0f / sqrtf(Dot(in, in)));
}

static __inline__ int IsAbove(float a, float b)
{
    return a > b;
}

void ExpatPedestrian_Update__FP4Mobyf(Moby *self, float dt)
{
    PedestrianState *state = self->state;
    unsigned char form;
    int flags;

    if (!VehicleSection_IsGroupCollidable__Fi(self->group)) {
        IgnoreEntry(&state->handle);
        self->flags = (self->flags & ~8) | 0x820;
        return;
    }
    state->unk_90 = 0;
    form = self->form;
    self->form = CHEAT_IsActive__FUi(9) != 0;
    if (form != self->form && self->object != 0) {
        ApeObj *object = self->object;

        object->vtbl->setGeometry((char *)object + object->vtbl->setGeometryDelta,
                                  self->type->forms[self->form].geometry);
    }
    if (self->flags & 8) {
        GU_Fall__FP4VEC3fT0fii(&self->pos, 0.5f, &state->velocity, 9.8f * (1.0f / 25.0f) * (1.0f / 25.0f), 0x38, 0);
        if (state->inSection && MOBY_GetMobyAnimTime__FPC4Moby(self) < 20.0f * (1.0f / 25.0f)) {
            self->pos.z += 1.0f;
            state->groundHeight = self->pos.z;
        }
        if (MOBY_GetMobyAnim__FPC4Moby(self) == 22 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            ExpatPedestrian_BlowUp__FP4Moby(self);
            self->flags |= 0x20;
            state->shots = 0;
            state->delay = 0;
            if (state->inSection) {
                VehicleSection_RemoveDynamicMoby__FP4Moby(self);
            }
            state->inSection = 0;
            ExpatPedestrian_ChangeSubstate__FP4MobyUi(self, 1);
            state->rotation = D_L17_0032CDA0;
            Copy(&self->pos, &state->startPos);
            self->phase = 0;
        }
        return;
    }
    flags = self->flags;
    flags &= ~0x20;
    flags &= ~0x800;
    self->flags = flags;
    switch (self->mode) {
    case 0: {
        VEC3 colPos;
        CollSurfaceInfo info;
        int group;
        float distance;
        float startY;
        unsigned char hit;

        VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&colPos, &self->pos, &group, 0);
        startY = colPos.y;
        colPos.y += 0.5f;
        hit = MOBYCOLL_CollideDownRayWithWorldGroupMask__FPfP15CollSurfaceInfoPC4VEC3fiiUi(&distance, &info, &colPos,
            colPos.y - G_dynaGrid[0].min.y, 0x78, 0, 1 << group);
        if (hit) {
            if (distance < 1.0f) {
                colPos.y -= distance;
            }
            self->pos.y += colPos.y - startY;
        }
        state->onMoby = !hit || info.type == 2;
        self->mode++;
        break;
    }
    default:
        if (state->onMoby && !VehicleSection_ClampToFloor__FP4VEC3fT0Pi(&self->pos, 0.5f, 0, 0)) {
            self->flags |= 8;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 22, 0.125f, 0, 1, 0.0f);
            return;
        }
    }
    {
        VEC3 target;
        VEC3 toTarget;
        VEC3 forward;
        float distance;

        Copy(&target, &g_cvPMoby->pos);
        if (target.z <= self->pos.z) {
            Sub(&toTarget, &target, &self->pos);
            distance = Dot(&toTarget, &toTarget);
            if (distance <= 55.0f * 55.0f) {
                if (distance <= 10.0f * 10.0f && ExpatPedestrian_CheckRunOver__FP4Moby(self)) {
                    return;
                }
                Normalize(&toTarget, &toTarget);
                Normalize(&forward, &self->forward);
                if (IsAbove(Dot(&toTarget, &forward), 0.70710677f)) {
                    ExpatPedestrian_UpdateSnipe__FP4Moby(self);
                }
            }
        }
    }
}
