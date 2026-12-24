/* Yeti_Update__FP4Mobyf -- 568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the yeti: it takes a boulder once its section can be reached, throws it when the
 * player enters its trigger, leaves the picture once the camera has gone past it, and starts
 * again when its group is no longer in use. All three components of the vector to the
 * camera are stored, but only z is read.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct Animation Animation;

/* One entry of a C++ virtual table. */
typedef struct {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    void (*function)(void *self, float time);        /* 0x04 */
} VirtualEntry;

struct Animation {
    char pad_00[0x24];
    const VirtualEntry *table;              /* 0x24 */
};

typedef struct MobySub {
    Animation *animation;                   /* 0x00 */
} MobySub;

typedef struct YetiParams {
    struct Moby *section;                   /* 0x00 */
    void *trigger;                          /* 0x04 */
} YetiParams;

typedef struct YetiState {
    struct Moby *boulder;                   /* 0x00 */
} YetiState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x05];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x02];
    MobySub *sub;                           /* 0x48 */
    char pad_4C[0x08];
    YetiParams *params;                     /* 0x54 */
    YetiState *state;                       /* 0x58 */
    char pad_5C[0x08];
    int flags;                              /* 0x64 */
    char pad_68[0x13];
    unsigned char group;                    /* 0x7B */
} Moby;

enum {
    YETI_WAIT,
    YETI_READY,
    YETI_THROWN,
    YETI_GONE
};

extern Moby *g_vsPCurrentSection;
extern struct { Moby *moby; } g_cvPMoby;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;

extern int VehicleSection_IsSectionCollidable__FP4Moby(Moby *section);
extern int VehicleSection_IsGroupCollidable__Fi(int group);
extern Moby *YetiBoulder_Create__FPC7MATRIX4(const MATRIX4 *matrix);
extern void YetiBoulder_Throw__FP4Moby(Moby *boulder);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);

/* Puts the moby at the start of an animation, its other animation object included. */
static __inline__ void ResetAnimation(Moby *moby, unsigned int anim, float time)
{
    Animation *animation;

    MOBY_SnapMobyAnim__FP4MobyUif(moby, anim, time);
    animation = moby->sub->animation;
    if (animation != 0) {
        animation->table[7].function((char *)animation + animation->table[7].delta, time);
    }
}

static __inline__ MATRIX4 *CameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ VEC3 *Position(MATRIX4 *matrix)
{
    return (VEC3 *)&matrix->row[3];
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void Yeti_Update__FP4Mobyf(Moby *self, float dt)
{
    YetiParams *params = self->params;
    YetiState *state = self->state;

    switch (self->mode) {
    case YETI_WAIT:
        if (state->boulder == 0 && VehicleSection_IsSectionCollidable__FP4Moby(params->section)) {
            self->flags &= ~0x20;
            state->boulder = YetiBoulder_Create__FPC7MATRIX4(&self->matrix);
            if (state->boulder == 0) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                return;
            }
        }
        if (g_vsPCurrentSection == params->section) {
            self->flags &= ~0x800;
            self->mode = YETI_READY;
        } else {
            float time;

            time = 0.0f;
            ResetAnimation(self, 0, time);
        }
        break;
    case YETI_READY:
        self->flags |= 0x800;
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, Position(&g_cvPMoby.moby->matrix))) {
            self->flags &= ~0x800;
            self->mode = YETI_THROWN;
            YetiBoulder_Throw__FP4Moby(state->boulder);
        }
        break;
    case YETI_THROWN: {
        VEC3 toCamera;

        Subtract(&toCamera, (const VEC3 *)&CameraMatrix()->row[3], (const VEC3 *)&self->matrix.row[3]);
        if (toCamera.z > 0.0f) {
            self->flags |= 0x20;
            self->mode = YETI_GONE;
        }
        break;
    }
    case YETI_GONE:
        if (!VehicleSection_IsGroupCollidable__Fi(self->group)) {
            MOBY_SnapMobyAnim__FP4MobyUif(self, 0, 0.0f);
            self->flags |= 0x800;
            state->boulder = 0;
            self->mode = YETI_WAIT;
        }
        break;
    }
}
