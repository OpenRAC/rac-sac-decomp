/* VehicleSection_Activate__FP4MobyT0 -- 1476 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a vehicle section the current one and restores its scenery. When the player
 * comes from another section, the world is moved so that both sections join, and the
 * previous section is drawn behind; the sections that follow are drawn ahead.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Tie Tie;
typedef struct Shrub Shrub;

typedef struct SectionTrigger {
    char pad_00[0x14];
    VEC3 start;                     /* 0x14 */
    char pad_20[4];
    VEC3 end;                       /* 0x24 */
    char pad_30[4];
    VEC3 pos;                       /* 0x34 */
} SectionTrigger;

typedef struct VehicleSectionData {
    SectionTrigger *trigger;        /* 0x00 */
    struct Moby *next;              /* 0x04 */
    char pad_08[4];
    unsigned char group;            /* 0x0C */
    char pad_0D;
    unsigned char endsChallenge;    /* 0x0E */
} VehicleSectionData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    VehicleSectionData *data;       /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
} Moby;

typedef struct SectionGroup {
    Tie **ties;                     /* 0x00 */
    int tieCount;                   /* 0x04 */
    Shrub **shrubs;                 /* 0x08 */
    int shrubCount;                 /* 0x0C */
    Moby **mobys;                   /* 0x10 */
    int mobyCount;                  /* 0x14 */
} SectionGroup;

extern Moby *g_vsPCurrentSection;
extern Moby *D_L08_001F07F4;
extern unsigned char D_L08_001F0800;
extern int D_L08_001F0804;
extern int D_L08_001F0808;
extern SectionGroup D_L08_003225F0[];
extern Moby *D_L08_003228F0[];

extern void LEVEL_OverrideGroup__FUcb(unsigned char group, int flag);
extern void LEVEL_RestoreBackupTieMatrix__FP3Tie(Tie *tie);
extern void TIE_EnableCollision__FP3Tie(Tie *tie);
extern void LEVEL_RestoreBackupShrubMatrix__FP5Shrub(Shrub *shrub);
extern void SHRUB_EnableCollision__FP5Shrub(Shrub *shrub);
extern void LEVEL_RestoreBackupMobyMatrix__FP4Moby(Moby *moby);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void CAMDRIVER_Teleport__FPC4VEC3(const VEC3 *offset);
extern void PAR_TranslateAllSystems__FPC4VEC3(const VEC3 *offset);
extern void ShrapnelMoby_Translate__FPC4VEC3(const VEC3 *offset);
extern void VehicleObstacle_TranslateShrapnel__FPC4VEC3(const VEC3 *offset);
extern void SOUND_AddTranslate_WithoutCB__FP4VEC3(VEC3 *offset);
extern void FIRECRACKER_Translate__FPC4VEC3(const VEC3 *offset);
extern void LASERBOLTBASE_Translate__FPC4VEC3(const VEC3 *offset);
extern void Splash_Translate__FPC4VEC3(const VEC3 *offset);
extern void VehicleSection_Draw__FP4MobyPC4VEC3(Moby *self, const VEC3 *pos);
extern int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern void VehicleSectionEnder_TheEnd__Fv(void);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Move(VEC3 *position, const VEC3 *offset)
{
    position->x += offset->x;
    position->y += offset->y;
    position->z += offset->z;
}

static __inline__ const VEC3 *GetStart(const VehicleSectionData *data)
{
    return &data->trigger->start;
}

static __inline__ const VEC3 *GetEnd(const VehicleSectionData *data)
{
    return &data->trigger->end;
}

/* Way through a section, from its start to its end. */
static __inline__ void GetForward(VEC3 *out, const VehicleSectionData *data)
{
    Sub(out, GetEnd(data), GetStart(data));
}

/* Way through a section, from its end to its start. */
static __inline__ void GetBackward(VEC3 *out, const VehicleSectionData *data)
{
    Sub(out, GetStart(data), GetEnd(data));
}

/* Point where the next section is attached. */
static __inline__ void GetExit(VEC3 *out, const VehicleSectionData *data)
{
    VEC3 length;

    GetForward(&length, data);
    Add(out, &data->trigger->pos, &length);
}

/* Point where the previous section is attached. */
static __inline__ void GetEntrance(VEC3 *out, const VehicleSectionData *data)
{
    VEC3 length;

    GetBackward(&length, data);
    Add(out, &data->trigger->pos, &length);
}

/* Distance between the exit of a section and the entrance of the next one. */
static __inline__ void GetGap(VEC3 *out, const VehicleSectionData *from, const VehicleSectionData *to)
{
    VEC3 exit;

    GetExit(&exit, from);
    {
        VEC3 entrance;

        GetEntrance(&entrance, to);
        Sub(out, &entrance, &exit);
    }
}

/* Lifts a point and returns it. */
static __inline__ const VEC3 *Raise(VEC3 *v, float height)
{
    v->y += height;
    return v;
}

/* Moves the world so that the section begins where the previous one ends. */
static __inline__ void JoinPrevious(Moby *self, Moby *previous)
{
    VehicleSectionData *previousData = previous->data;
    VEC3 offset;
    Moby **it;
    Moby **end;

    GetGap(&offset, previousData, self->data);
    CAMDRIVER_Teleport__FPC4VEC3(&offset);
    PAR_TranslateAllSystems__FPC4VEC3(&offset);
    ShrapnelMoby_Translate__FPC4VEC3(&offset);
    VehicleObstacle_TranslateShrapnel__FPC4VEC3(&offset);
    SOUND_AddTranslate_WithoutCB__FP4VEC3(&offset);
    FIRECRACKER_Translate__FPC4VEC3(&offset);
    LASERBOLTBASE_Translate__FPC4VEC3(&offset);
    Splash_Translate__FPC4VEC3(&offset);
    end = D_L08_003228F0 + D_L08_001F0808;
    for (it = D_L08_003228F0; it != end; it++) {
        Move(&(*it)->pos, &offset);
        MOBY_Moved__FP4Moby(*it);
    }
    {
        VEC3 pos;
        VEC3 length;
        VEC3 entrance;

        GetEntrance(&entrance, self->data);
        GetBackward(&length, previous->data);
        Add(&pos, &entrance, &length);
        VehicleSection_Draw__FP4MobyPC4VEC3(previous, Raise(&pos, 0.01f));
    }
    D_L08_001F0800 = 1;
    if (VehicleChallengeController_GetCurrentChallenge__Fv() == 2 && previousData->endsChallenge) {
        VehicleSectionEnder_TheEnd__Fv();
    }
}

/* Point where the next section is attached, for a section that may have been drawn elsewhere. */
static __inline__ void GetDrawnExit(VEC3 *out, const Moby *section)
{
    VEC3 length;

    GetForward(&length, section->data);
    Add(out, &section->pos, &length);
}

/* Draws the sections that follow, up to the number to draw ahead. */
static __inline__ void DrawAhead(Moby *self)
{
    Moby *next = self->data->next;
    Moby *section = self;
    int i;

    for (i = 0; next != 0 && i < D_L08_001F0804; i++) {
        VEC3 exit;

        GetDrawnExit(&exit, section);
        {
            VEC3 length;
            VEC3 pos;

            GetForward(&length, next->data);
            Add(&pos, &exit, &length);
            pos.z -= 0.01f;
            VehicleSection_Draw__FP4MobyPC4VEC3(next, &pos);
        }
        section = next;
        next = section->data->next;
    }
}

void VehicleSection_Activate__FP4MobyT0(Moby *self, Moby *previous)
{
    VehicleSectionData *data = self->data;
    SectionGroup *group;

    LEVEL_OverrideGroup__FUcb(data->group, 1);
    self->flags &= ~0x20;
    g_vsPCurrentSection = self;
    group = &D_L08_003225F0[data->group];
    {
        Tie **end = group->ties + group->tieCount;
        Tie **it;

        for (it = group->ties; it != end; it++) {
            Tie *tie = *it;

            LEVEL_RestoreBackupTieMatrix__FP3Tie(tie);
            TIE_EnableCollision__FP3Tie(tie);
        }
    }
    {
        Shrub **end = group->shrubs + group->shrubCount;
        Shrub **it;

        for (it = group->shrubs; it != end; it++) {
            Shrub *shrub = *it;

            LEVEL_RestoreBackupShrubMatrix__FP5Shrub(shrub);
            SHRUB_EnableCollision__FP5Shrub(shrub);
        }
    }
    {
        Moby **end = group->mobys + group->mobyCount;
        Moby **it;

        for (it = group->mobys; it != end; it++) {
            Moby *moby = *it;

            if ((moby->flags & 7) == 1) {
                LEVEL_RestoreBackupMobyMatrix__FP4Moby(moby);
                MOBY_Moved__FP4Moby(moby);
            }
        }
    }
    LEVEL_RestoreBackupMobyMatrix__FP4Moby(self);
    self->mode = 2;
    D_L08_001F07F4 = previous;
    if (previous != 0) {
        JoinPrevious(self, previous);
    } else {
        D_L08_001F0800 = 0;
    }
    DrawAhead(self);
}
