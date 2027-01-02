/* Lvl07Lock_Update__FP4Mobyf -- 2436 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the lock of the generators: once all of them are inactive it rises out of the way, and it comes back down when the
 * trigger is entered. While it moves it shakes the camera, throws dust and keeps its entry in the dynamic grid current.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float progress;                 /* 0x70 */
} Moby;

typedef struct SoundHandle {
    unsigned char c[8];
} SoundHandle;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                       /* 0x0E */
    unsigned char grid;                       /* 0x0F */
    const Moby *owner;                        /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct Trigger Trigger;

/* One channel of the object that shows whether the lock is open. */
typedef struct LockChannel {
    char pad_00[0xC];
    float *value;                   /* 0x0C */
} LockChannel;

typedef struct LockDisplay {
    char pad_00[4];
    LockChannel *channels;          /* 0x04 */
} LockDisplay;

typedef struct LockParams {
    Moby *generators[4];            /* 0x00 */
    LockDisplay *display;           /* 0x10 */
    int channel;                    /* 0x14 */
    const Trigger *trigger;         /* 0x18 */
} LockParams;

typedef struct LockState {
    WorldGridTransientLink link;    /* 0x00 */
    SoundHandle sound;              /* 0x18 */
    unsigned int playing;           /* 0x20 */
} LockState;

/* Whether the moving sound has to be started again. */
typedef struct LockSoundCheck {
    unsigned char needed;           /* 0x00 */
} LockSoundCheck;

typedef struct DEBRIS_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float floorY;                   /* 0x0C */
    const void *config;             /* 0x10 */
} DEBRIS_SphereEmitter;

typedef struct GENPAR_UVColorRotVelGravConfig {
    float lifetime;                 /* 0x00 */
} GENPAR_UVColorRotVelGravConfig;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
    float maxRadius;                /* 0x10 */
    float radiusStep;               /* 0x14 */
} GENPAR_SphereVolume;

extern WorldGrid G_dynaGrid[];
extern int G_invalidSoundHandle;
extern unsigned int g_frameCount;
extern VEC3 g_zeroVec3;
extern char D_L20_0023E530[];
extern int D_L20_00206D04;
extern int D_L20_00206D08;
extern GENPAR_UVColorRotVelGravConfig D_L20_00206D10;

extern float fabsf(float x);
extern int Lvl07Generator_IsInactive__FP4Moby(Moby *self);
extern int Lvl07Generator_StayInactive__FP4Moby(Moby *self);
extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(SoundHandle *sound);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern void CAMSHAKE_RandomImpulse__Fff(float strength, float duration);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void EmitParticles__FiPC20DEBRIS_SphereEmitteriff(int system, const DEBRIS_SphereEmitter *emitter, int count, float time, float timeStep);
extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(int system, const GENPAR_UVColorRotVelGravConfig *config, const GENPAR_SphereVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void RemoveLink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void InsertLink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                  unsigned int attributes, int grid)
{
    RemoveLink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

/* Moves the entry to the cells the moby covers now. */
static __inline__ void UpdateLink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        RemoveLink(link);
}

static __inline__ int IsSoundSet(const SoundHandle *sound)
{
    SoundHandle asset = *sound;

    return SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&asset);
}

static __inline__ int IsPlaying(unsigned int playing)
{
    return SOUND_IsHandleValid__FUi(playing);
}
static __inline__ LockSoundCheck NeedsSound(const LockState *state)
{
    LockSoundCheck check;

    check.needed = IsSoundSet(&state->sound) && !IsPlaying(state->playing);
    return check;
}
static __inline__ void StopSound(LockState *state)
{
    if (SOUND_IsHandleValid__FUi(state->playing)) {
        SOUND_StopPositionalSound__FUib(state->playing, 0);
        state->playing = G_invalidSoundHandle;
    }
}

/* Eases from one value to the other as t goes from 0 to 1. */
static __inline__ float SmoothStep(float from, float to, float t)
{
    if (t <= 0.0001f)
        return from;
    if (t >= 0.999f)
        return to;
    return (to - from) * (t * t * -2.0f * t + t * t * 3.0f) + from;
}

static __inline__ unsigned char NearlyEqual(float a, float b)
{
    if (!(fabsf(a - b) <= 0.00001f))
        return 0;
    return 1;
}

/* Advances the progress and the eased value; tells when the end is reached. */
static __inline__ unsigned char Ease(float *value, float *progress, float from, float to, float step)
{
    *progress += step;
    if (*progress > 1.0f)
        *progress = 1.0f;
    *value = SmoothStep(from, to, *progress);
    if (!NearlyEqual(*progress, 1.0f))
        return 0;
    return 1;
}

static __inline__ void CopyVector(VEC3 *to, const VEC3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

/* Rubble that falls from the top of the way. */
static __inline__ void DropRubble(const Moby *self, float top, float bottom)
{
    DEBRIS_SphereEmitter emitter;

    emitter.config = D_L20_0023E530;
    CopyVector(&emitter.center, &self->pos);
    emitter.center.y = top;
    emitter.floorY = bottom;
    EmitParticles__FiPC20DEBRIS_SphereEmitteriff(D_L20_00206D04, &emitter, 2, 0.0f, 1.0f);
}

static __inline__ void EmitDust(const Moby *self)
{
    GENPAR_SphereVolume volume;
    float time = 0.0f;
    float timeStep = 0.0f;

    CopyVector(&volume.center, &self->pos);
    volume.radius = 4.0f;
    volume.maxRadius = 4.1f;
    volume.radiusStep = (4.1f - 4.0f) * 4.6566128730773926e-10f;
    GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(
        D_L20_00206D08, &D_L20_00206D10, &volume, &g_zeroVec3, 1, time, timeStep);
}

void Lvl07Lock_Update__FP4Mobyf(Moby *self, float dt)
{
    LockParams *params = self->params;
    LockState *state = self->state;
    unsigned int i;

    if (self->mode == 0) {
        for (i = 0; i < 4.0f; i++) {
            if (params->generators[i] != 0 && !Lvl07Generator_IsInactive__FP4Moby(params->generators[i]))
                return;
        }
        for (i = 0; i < 4.0f; i++) {
            if (params->generators[i] != 0)
                Lvl07Generator_StayInactive__FP4Moby(params->generators[i]);
        }
        if (params->display != 0)
            *params->display->channels[params->channel].value = 1.0f;
        self->progress = 0.0f;
        self->mode = 1;
    } else if (self->mode == 1) {
        float bottom, top;

        if (NeedsSound(state).needed)
            state->playing = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &state->sound, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        bottom = LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->row[3].y;
        top = bottom + 6.0f;
        if (Ease(&self->pos.y, &self->progress, bottom, top, 1.0f / 75.0f)) {
            StopSound(state);
            self->mode = 2;
            self->flags |= 0x10;
        }
        CAMSHAKE_RandomImpulse__Fff(1.0f, 1.0f);
        UpdateLink(&state->link, GetCollisionAttributes(self));
        if ((g_frameCount & 3) == 0)
            DropRubble(self, top, bottom);
        EmitDust(self);
    } else if (self->mode == 3) {
        if (NeedsSound(state).needed)
            state->playing = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &state->sound, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        if (self->phase == 0) {
            if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
                self->phase = 1;
                self->progress = 0.0f;
            }
        } else {
            float bottom = LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->row[3].y;
            float top = bottom + 6.0f;

            if (Ease(&self->pos.y, &self->progress, top, bottom, 1.0f / 75.0f)) {
                StopSound(state);
                self->mode = 0;
            }
            CAMSHAKE_RandomImpulse__Fff(1.0f, 1.0f);
            UpdateLink(&state->link, GetCollisionAttributes(self));
            if ((g_frameCount & 3) == 0)
                DropRubble(self, top, bottom);
            EmitDust(self);
        }
    }
}
