/* CanalBuildingCollapse_Update__FP4Mobyf -- 1076 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets a canal building fall over once it has been hit: drops its crates, tips
 * it faster and faster until it lies flat, and keeps its place in the grid.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SoundHandle {
    unsigned int bank;
    unsigned int id;
} SoundHandle;

typedef struct ApeObj ApeObj;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;            /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;                             /* 0x0F */
    const struct Moby *owner;                       /* 0x10 */
    struct WorldGridTransientLink **previous;       /* 0x14 */
} WorldGridTransientLink;

typedef struct CollapseParams {
    unsigned char fallsLeft;        /* 0x00 */
} CollapseParams;

typedef struct CollapseState {
    WorldGridTransientLink link;    /* 0x00 */
    float speed;                    /* 0x18 */
    int hits;                       /* 0x1C */
    float angle;                    /* 0x20 */
} CollapseState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[6];
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    CollapseParams *params;         /* 0x54 */
    CollapseState *state;           /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[0x13];
    unsigned char group;            /* 0x7B */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern SoundHandle g_l06rSoundHandle[];

extern int VehicleSection_IsGroupCollidable__Fi(int group);
extern void SetVisible__6ApeObjbT1(ApeObj *object, int visible, int recurse);
extern void CrateAmmoVehicle_Spawn__FPC4VEC3(const VEC3 *pos);
extern void CrateHealthVehicle_Spawn__FPC4VEC3(const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float dist, unsigned char c, int d);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void VEC_rotateMatrix4AroundZNoTranslate__FP7MATRIX4f(MATRIX4 *m, float angle);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

#define HALF_PI 1.57079637f

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void PlaySound(Moby *moby, const SoundHandle *sounds, int index)
{
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &sounds[index], 1.0f, 1.0f, 1, 1.0f, 0, 0);
}

static __inline__ unsigned int GetGridFlags(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int flags = base | 0x81;

    if (form->unk_0C == 0) {
        flags = alt;
    }
    if (form->unk_10 != 0) {
        flags |= 0x100;
    }
    if (form->unk_14 != 0) {
        flags |= 0x200;
    }
    if (moby->type->category == 1) {
        flags |= 0x800;
    }
    return flags;
}

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float width = max->x - min->x;
    float depth = max->z - min->z;

    if (width > 8.0f || depth > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Insert(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int flags, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, flags);
}

static __inline__ void UpdateLink(WorldGridTransientLink *link, unsigned int flags)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        Insert(link, &min, &max, flags, IsLarge(&min, &max));
    } else {
        Unlink(link);
    }
}

void CanalBuildingCollapse_Update__FP4Mobyf(Moby *self, float dt)
{
    CollapseParams *params = self->params;
    CollapseState *state = self->state;
    VEC3 pos;

    if (VehicleSection_IsGroupCollidable__Fi(self->group) && self->mode == 0) {
        self->flags &= ~0x20;
        if (self->object) {
            SetVisible__6ApeObjbT1(self->object, 1, 0);
        }
    }
    switch (self->mode) {
    case 0:
        if (state->hits > 0) {
            Copy(&pos, (const VEC3 *)&self->matrix.pos);
            pos.x += params->fallsLeft ? 9.0f : -9.0f;
            pos.y += 4.0f;
            pos.z -= 10.0f;
            CrateAmmoVehicle_Spawn__FPC4VEC3(&pos);
            pos.x += params->fallsLeft ? -5.0f : 5.0f;
            CrateHealthVehicle_Spawn__FPC4VEC3(&pos);
            self->mode = 1;
            PlaySound(self, g_l06rSoundHandle, 20);
        }
        break;
    case 1:
        if (params->fallsLeft) {
            state->speed -= 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
            state->angle -= state->speed;
        } else {
            state->speed += 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
            state->angle += state->speed;
        }
        if (state->angle >= HALF_PI) {
            float excess = state->angle - HALF_PI;

            if (state->speed > 0.0f) {
                state->speed -= excess;
            } else {
                state->speed += excess;
            }
            Copy(&pos, (const VEC3 *)&self->matrix.pos);
            pos.x += params->fallsLeft ? 9.0f : -9.0f;
            pos.z -= 2.0f;
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x33, &pos);
            PlaySound(self, g_l06rSoundHandle, 25);
            self->mode = 2;
        }
        VEC_rotateMatrix4AroundZNoTranslate__FP7MATRIX4f(&self->matrix, state->speed);
        UpdateLink(&state->link, GetGridFlags(self) | 0x400);
        break;
    case 2:
        if (!VehicleSection_IsGroupCollidable__Fi(self->group)) {
            state->speed = 0.0f;
            state->hits = 0;
            state->angle = 0.0f;
            self->mode = 0;
        }
        break;
    }
}
