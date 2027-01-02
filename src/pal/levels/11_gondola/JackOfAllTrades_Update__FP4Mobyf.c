/* JackOfAllTrades_Update__FP4Mobyf -- 1456 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the boss: runs its state machine at scale one, follows it with the camera unless
 * it is idle, grows it to three times its size after the first damage, runs the steps of the
 * laser phase, relinks its collision and refreshes the boss bar and the damage flash.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct SoundHandle {
    int bank;                                   /* 0x00 */
    int id;                                     /* 0x04 */
} SoundHandle;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;                         /* 0x0F */
    const struct Moby *owner;                   /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct State {
    int field_00;
    void *owner;                                /* 0x04 */
    const void *vtbl;                           /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                               /* 0x00 */
    State *current;                             /* 0x04 */
    State *previous;                            /* 0x08 */
    void *owner;                                /* 0x0C */
    struct Moby *moby;                          /* 0x10 */
} StateMachine;

typedef struct JackData {
    float health;                               /* 0x000 */
    char pad_04[4];
    WorldGridTransientLink link;                /* 0x008 */
    char pad_20[0x18];
    unsigned char moved;                        /* 0x038 */
    char pad_39[3];
    float flash;                                /* 0x03C */
    float scale;                                /* 0x040 */
    char pad_44[8];
    int growthTicks;                            /* 0x04C */
    int growth;                                 /* 0x050 */
    char pad_54[0x28];
    State idle;                                 /* 0x07C */
    char pad_88[0x84];
    StateMachine machine;                       /* 0x10C */
    char pad_120[0x34];
    QUAT lookRotation;                          /* 0x154 */
    char pad_164[0x10];
    QUAT lookTarget;                            /* 0x174 */
    float lookSpeed;                            /* 0x184 */
    int laserSound;                             /* 0x188 */
    float laserTime;                            /* 0x18C */
    unsigned char laserPhase;                   /* 0x190 */
} JackData;

typedef struct JackParams {
    char pad_00[0x60];
    float maxHealth;                            /* 0x60 */
} JackParams;

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C;                               /* 0x0C */
    int field_10;                               /* 0x10 */
    int field_14;                               /* 0x14 */
    char pad_18[0x14];
    float field_2C;                             /* 0x2C */
    char pad_30[4];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                            /* 0x04 */
    char pad_08[0x43];
    unsigned char field_4B;                     /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                                   /* 0x30 */
    char pad_3C[4];
    MobyType *type;                             /* 0x40 */
    unsigned char form;                         /* 0x44 */
    unsigned char mode;                         /* 0x45 */
    char pad_46[0xE];
    JackParams *params;                         /* 0x54 */
    JackData *state;                            /* 0x58 */
    char pad_5C[8];
    int flags;                                  /* 0x64 */
    char pad_68[4];
    unsigned int color;                         /* 0x6C */
} Moby;

extern WorldGrid G_dynaGrid[];
extern const QUAT D_L11_003C4130;
extern SoundHandle D_L11_003C92F8;
extern SoundHandle D_L11_003C9300;

#define SHOW_HELP(text, id)                                                 \
    do {                                                                    \
        HUDHELP_ForgetHelpWasShown__Fi(id);                                 \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0);           \
    } while (0)

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, void *m, float x, float y, float z);
extern void Update__12StateMachinef(StateMachine *self, float dt);
extern float CAMERA_GetFov__Fv(void);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov, int snap);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern int LevelMusic_IsVOPlayingOrQueued__Fv(void);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void HUDBOSSBAR_Refresh__FUiffUc(unsigned int name, float max, float value, unsigned char time);

static __inline__ void ScaleMatrix(Moby *moby, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, moby, scale, scale, scale);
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

static __inline__ void Relink(WorldGridTransientLink *link, VEC3 *min, VEC3 *max, unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned int GetGridAttributes(const Moby *self)
{
    const MobyForm *form = &self->type->forms[self->form];
    unsigned int flags = self->flags;
    unsigned int base = flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int attributes = base | 0x81;

    if (form->field_0C == 0) {
        attributes = plain;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->field_4B == 1) {
        attributes |= 0x800;
    }
    if ((flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void UpdateLink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        Relink(link, &min, &max, attributes, IsLarge(&min, &max));
    } else {
        Unlink(link);
    }
}

void JackOfAllTrades_Update__FP4Mobyf(Moby *self, float dt)
{
    JackData *state = self->state;
    JackParams *params = self->params;

    if (self->mode != 0) {
        StateMachine *machine = &state->machine;

        ScaleMatrix(self, 1.0f / state->scale);
        state->lookTarget = D_L11_003C4130;
        Update__12StateMachinef(machine, dt);
        if (machine->current != &state->idle) {
            CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&self->pos, 1.0f, -CAMERA_GetFov__Fv(), 0);
            MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&state->lookRotation, &state->lookSpeed, &state->lookTarget, 15.0f * (1.0f / 25.0f), 0.60653067f);
        }

        if (state->growth == 1) {
            if (!LevelMusic_IsVOPlayingOrQueued__Fv()) {
                SHOW_HELP("qw_jack_adjustment", -0x11F);
                state->growth = 2;
            }
        } else if (state->growth == 2) {
            float ticks = ++state->growthTicks;

            if (ticks >= 50.0f) {
                if (ticks == 50.0f)
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003C9300, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                state->scale += 1.0f / 25.0f;
                if (state->scale >= 3.0f) {
                    state->scale = 3.0f;
                    state->growth = 3;
                }
                self->type->forms[self->form].field_2C = (state->scale - 2.0f) * 1.5f + 2.0f;
            }
        }

        if (state->laserPhase == 0) {
            if (state->health <= params->maxHealth * 0.75f && !LevelMusic_IsVOPlayingOrQueued__Fv()) {
                SHOW_HELP("qw_jack_adjustment2", -0x120);
                state->laserPhase = 1;
            }
        } else if (state->laserPhase == 1) {
            if (!LevelMusic_IsVOPlayingOrQueued__Fv()) {
                state->laserPhase = 2;
                state->laserTime = 0.0f;
                state->laserSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003C92F8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        } else if (state->laserPhase == 2) {
            state->laserTime += 1.0f / 25.0f;
            if (state->laserTime >= 5.0f && !LevelMusic_IsVOPlayingOrQueued__Fv()) {
                SHOW_HELP("qw_jack_adjustment3", -0x121);
                state->laserPhase = 3;
                MOBY_StopSound__FUi(state->laserSound);
            }
        }

        ScaleMatrix(self, state->scale);
        if (state->moved && (self->flags & 1)) {
            UpdateLink(&state->link, GetGridAttributes(self) | 0x10);
            state->moved = 0;
        }
        HUDBOSSBAR_Refresh__FUiffUc(0x1773, params->maxHealth, state->health, 0x4B);

        if (self->flags & 0x40) {
            state->flash += 1.0f / 5.0f;
            if (state->flash >= 1.0f) {
                self->flags &= ~0x40;
            } else {
                unsigned int level = (unsigned int)(state->flash * 255.0f);

                self->color = 0xFF000000 | (level << 16) | (level << 8) | 0xFF;
            }
        }
    }
}
