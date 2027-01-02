/* Lvl08ThornSpawner_Update__FP4Mobyf -- 768 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Waits for the player to enter its trigger, then regularly marks where he is
 * heading and sends up five thorns there, in a line while there is room and
 * around the spot otherwise.
 * As in the retail code, the timer is cleared a second time after the fifth thorn.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct ThornSpawnerParams {
    const void *trigger;            /* 0x00 */
    const struct Moby *obstacles;   /* 0x04 */
    float interval;                 /* 0x08 */
    int unk_0C;                     /* 0x0C */
    unsigned char needsEye;         /* 0x10 */
} ThornSpawnerParams;

typedef struct ThornSpawnerState {
    VEC3 target;                    /* 0x00 */
    VEC3 center;                    /* 0x0C */
    unsigned char radial;           /* 0x18 */
} ThornSpawnerState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    ThornSpawnerParams *params;     /* 0x54 */
    ThornSpawnerState *state;       /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x70];
    VEC3 velocity;                  /* 0xAC */
    char pad_B8[0x1A8];
    Moby *moby;                     /* 0x260 */
    unsigned int flags;             /* 0x264 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const void *trigger);
extern int KudzuEye_CanItemUpdate__F19KudzuEyeAttackTypesi(int attack, int index);
extern void Lvl08ThornsSpawner_GetRadialPosition__FP4MobyP4VEC3T1(Moby *self, VEC3 *position, VEC3 *normal);
extern int Lvl08ThornsSpawner_GetLinearPosition__FP4MobyP4VEC3T1(Moby *self, VEC3 *position, VEC3 *normal);
extern Moby *Lvl08Thorns_Spawn__FPC4VEC3T0(const VEC3 *position, const VEC3 *normal);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float LengthSqXZ(const VEC3 *v)
{
    return v->x * v->x + v->z * v->z;
}

/* Unit direction of a vector on the ground plane; left alone when it is almost zero. */
static __inline__ void GetDirectionXZ(VEC2 *out, const VEC3 *v)
{
    float scale = LengthSqXZ(v);

    if (scale < 9.53674316e-07f)
        return;
    scale = 1.0f / sqrtf(scale);
    out->x = scale * v->x;
    out->y = scale * v->z;
}

/* The point at some distance in front of a moby, on the ground plane. */
static __inline__ void AddForwardXZ(VEC3 *out, const VEC3 *from, const Moby *moby, float distance)
{
    out->x = from->x + moby->matrix.forward.x * distance;
    out->z = from->z + moby->matrix.forward.z * distance;
}

void Lvl08ThornSpawner_Update__FP4Mobyf(Moby *self, float dt)
{
    ThornSpawnerParams *params = self->params;
    ThornSpawnerState *state = self->state;

    if (self->mode == 0) {
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            self->timer = 0.0f;
            self->mode = 1;
        }
    } else if (self->mode == 1) {
        if (params->needsEye && !KudzuEye_CanItemUpdate__F19KudzuEyeAttackTypesi(1, -1))
            return;
        if (!GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            self->mode = 0;
            return;
        }
        self->timer += 1.0f / 25.0f;
        if (self->timer >= params->interval) {
            PLAYER *player = g_pActivePlayer;

            if (player->flags & 2) {
                Copy(&state->center, &player->pos);
                state->radial = 0;
                if (LengthSqXZ(&player->velocity) >= 0.01f) {
                    VEC2 dir;

                    GetDirectionXZ(&dir, &player->velocity);
                    state->target.x = player->pos.x + dir.x * 10.0f;
                    state->target.z = player->pos.z + dir.y * 10.0f;
                } else {
                    AddForwardXZ(&state->target, &player->pos, player->moby, 10.0f);
                }
                state->target.y = player->moby->matrix.pos.y;
                self->mode = 2;
                self->timer = 0.0f;
                self->phase = 0;
            }
        }
    } else if (self->mode == 2) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 0.3f) {
            VEC3 position;
            VEC3 normal;

            if (state->radial) {
                Lvl08ThornsSpawner_GetRadialPosition__FP4MobyP4VEC3T1(self, &position, &normal);
            } else if (!Lvl08ThornsSpawner_GetLinearPosition__FP4MobyP4VEC3T1(self, &position, &normal)) {
                state->radial = 1;
                Lvl08ThornsSpawner_GetRadialPosition__FP4MobyP4VEC3T1(self, &position, &normal);
            }
            Lvl08Thorns_Spawn__FPC4VEC3T0(&position, &normal);
            self->timer = 0.0f;
            self->phase++;
            if (self->phase >= 5) {
                self->timer = 0.0f;
                self->mode = 1;
            }
        }
    }
}
