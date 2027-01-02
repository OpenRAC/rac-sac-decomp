/* ArenaLizardThugHomingBeacon_Update__FP4Mobyf -- 1252 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the homing beacon: it floats towards the player, keeps the laser's origin at
 * its owner, turns the laser on once it is above the player, and blinks and beeps every
 * fifth update. It goes away with its owner or when its time is over.
 * The height difference to the player is computed, then replaced by zero.
 * A velocity close to zero is copied and written back unchanged. The mode with the laser
 * on is tested for, but its case is empty.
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

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct BeaconFlashConfig;
struct DustyLaserConfig;

typedef struct DustyLaserGroup {
    char pad_00[0x1C];
} DustyLaserGroup;

typedef struct HomingBeaconContent {
    struct Moby *owner;             /* 0x00 */
    const void *vtable;             /* 0x04 */
    VEC3 velocity;                  /* 0x08 */
    unsigned int blinkCounter;      /* 0x14 */
    VEC3 laserOrigin;               /* 0x18 */
    DustyLaserGroup laser;          /* 0x24 */
} HomingBeaconContent;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    HomingBeaconContent *content;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct BeaconFlash {
    float life;                     /* 0x00 */
    VEC3 pos;                       /* 0x04 */
    const struct BeaconFlashConfig *config;     /* 0x10 */
} BeaconFlash;

extern const VEC3 g_althb_offset;
extern int D_L03_00294C58;
extern int D_L03_00294BC0;
extern const struct DustyLaserConfig D_L03_002D4D28;
extern const struct BeaconFlashConfig D_L03_00294BC8;
extern SOUND_ASSET_HANDLE D_L03_003D6600;
extern SOUND_ASSET_HANDLE D_L03_003D6610;

extern float sqrtf(float x);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a1, int a2, int a3);
extern void DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(
    DustyLaserGroup *group, const struct DustyLaserConfig *config, int count);
extern void DustyLaser_Create__FP15DustyLaserGroupPC4VEC3T1(DustyLaserGroup *group, const VEC3 *start,
                                                            const VEC3 *end);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
                                                                  float volume, float pitch, int b,
                                                                  float distance, unsigned char c, int d);

static __inline__ void EmitFlash(int system, const VEC3 *pos, const struct BeaconFlashConfig *config)
{
    int count;
    BeaconFlash *flash = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        flash->life = 1.0f;
        flash->pos = *pos;
        flash->config = config;
    }
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(LengthSquared(v));
}

/* Makes a vector one unit long and returns its old length; a vector close to zero is
 * replaced by the given one. */
static __inline__ float Normalize(VEC3 *v, const VEC3 *fallback)
{
    float len2 = LengthSquared(v);
    float length;

    if (len2 < 9.5367431640625e-07f) {
        Copy(v, fallback);
        return 0.0f;
    }
    length = sqrtf(len2);
    Scale(v, 1.0f / length);
    return length;
}

/* Gives a vector a new length; a vector close to zero is left as it was. */
static __inline__ void SetLength(VEC3 *v, float length)
{
    VEC3 old;
    float len2;

    Copy(&old, v);
    len2 = LengthSquared(v);

    if (len2 < 9.5367431640625e-07f) {
        Copy(v, &old);
        return;
    }
    Scale(v, length / sqrtf(len2));
}

/* Limits the movement of one update to 0.22 (5.5 / 25) units. */
static __inline__ void LimitSpeed(VEC3 *v)
{
    float length = Length(v);

    if (length > 5.5f * (1.0f / 25.0f)) {
        length = 5.5f * (1.0f / 25.0f);
    }
    SetLength(v, length);
}

static __inline__ int IsDestroyed(const Moby *moby)
{
    return moby->flags & 6;
}

static __inline__ int IsDisabled(const Moby *moby)
{
    return moby->flags & 8;
}

void ArenaLizardThugHomingBeacon_Update__FP4Mobyf(Moby *self, float dt)
{
    HomingBeaconContent *content = self->content;

    self->timer -= dt;
    if (self->timer < 0.0f || IsDestroyed(content->owner) || IsDisabled(content->owner)) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D6610, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    Copy(&content->laserOrigin, &content->owner->pos);
    AddTo(&content->laserOrigin, &g_althb_offset);

    switch (self->mode) {
    case 1:
        self->mode = 2;
        self->timer = 30.0f;
        break;

    case 2: {
        VEC3 step;
        float distance;

        Subtract(&step, ENEMYTARGET_GetTargetPos__FUi(0), &self->pos);
        step.y = 0.0f;
        distance = Normalize(&step, (const VEC3 *)&self->forward);
        if (distance < 0.5f) {
            self->mode = 3;
            DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(&content->laser, &D_L03_002D4D28,
                                                                             D_L03_00294C58);
            DustyLaser_Create__FP15DustyLaserGroupPC4VEC3T1(&content->laser, &self->pos, &content->laserOrigin);
        } else {
            Scale(&step, 45.0f * (1.0f / 25.0f) * (1.0f / 25.0f));
            AddTo(&content->velocity, &step);
            LimitSpeed(&content->velocity);
            AddTo(&self->pos, &content->velocity);
            content->blinkCounter++;
            if (content->blinkCounter >= 4) {
                EmitFlash(D_L03_00294BC0, &self->pos, &D_L03_00294BC8);
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D6600, 1.0f, 1.0f, 1, 1.0f,
                                                                      0, 0);
                content->blinkCounter = 0;
            }
        }
        break;
    }

    case 3:
        break;
    }
}
