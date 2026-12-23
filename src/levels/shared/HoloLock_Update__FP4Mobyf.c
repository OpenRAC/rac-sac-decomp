/* HoloLock_Update__FP4Mobyf -- 636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the holographic lock: spins and bobs it, queues its
 * effect while someone is near, and opens it when the player stands in the
 * trigger wearing one of the accepted disguises.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x04];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    float matrix[3][4];             /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float field_3C;                 /* 0x3C */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x0E];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct HoloLockParams {
    void *enterTrigger;             /* 0x00 */
    Moby *group;                    /* 0x04: mode holds the count, params the members */
    void *leaveTrigger;             /* 0x08 */
} HoloLockParams;

typedef struct HoloLockState {
    float bobX;                     /* 0x00 */
    float bobY;                     /* 0x04 */
    float bobSin;                   /* 0x08 */
    float bobCos;                   /* 0x0C */
    unsigned char denied;           /* 0x10 */
} HoloLockState;

extern PLAYER *g_pActivePlayer;
extern const SoundHandle D_L13_0039DF88;        /* accepted */
extern const SoundHandle D_L13_0039DF90;        /* denied */

extern void VEC_rotateMatrix4AroundY__FP7MATRIX4f(void *mtx, float angle);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void HoloLock_DrawEffect__FPC18DRAW_RenderContextPv(const void *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const void *, void *), void *data, unsigned int flags);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern int HoloDisguise_IsSameTypeForm__FUiUi(unsigned int type, unsigned int form);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

static __inline__ void CopyVector(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void StepOscillator(HoloLockState *state)
{
    float y = state->bobY * state->bobCos - state->bobX * state->bobSin;
    float x = state->bobX * state->bobCos + state->bobY * state->bobSin;

    state->bobX = x;
    state->bobY = y;
}

static __inline__ Moby **GetMember(const Moby *group, unsigned int i)
{
    return (Moby **)group->params + i;
}

static __inline__ unsigned char IsAcceptedForm(const Moby *other)
{
    return HoloDisguise_IsSameTypeForm__FUiUi(other->type->id, other->type->forms[other->form].id);
}

void HoloLock_Update__FP4Mobyf(Moby *self, float dt)
{
    HoloLockState *state = (HoloLockState *)self->state;
    HoloLockParams *params = (HoloLockParams *)self->params;
    VEC3 pos;
    Moby *found[12];
    int category = 1;

    CopyVector(&pos, &self->pos);
    VEC_rotateMatrix4AroundY__FP7MATRIX4f(self, 0.05f);
    CopyVector(&self->pos, &pos);
    self->pos.y += state->bobX * 0.005f;
    StepOscillator(state);
    if (MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 12, &self->pos, 0.5f, 9, 1, 14, category) > 0) {
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(HoloLock_DrawEffect__FPC18DRAW_RenderContextPv, self, 0);
    }
    switch (self->mode) {
    case 0:
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->enterTrigger, &g_pActivePlayer->pos)) {
            unsigned int count = params->group->mode;
            unsigned int i = 0;

            if (count != 0) {
                do {
                    if (IsAcceptedForm(*GetMember(params->group, i))) {
                        self->mode = 1;
                        break;
                    }
                    i++;
                } while (i < count);
            }
            if (self->mode == 0 && !state->denied) {
                state->denied = 1;
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L13_0039DF90, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        } else {
            state->denied = 0;
        }
        break;
    case 1:
        self->mode = 2;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L13_0039DF88, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        break;
    case 2:
        if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->leaveTrigger, &g_pActivePlayer->pos)) {
            self->mode = 0;
            state->denied = 0;
        }
        break;
    }
}
