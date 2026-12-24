/* PowerupHealthVehicle_InitBounce__FP4Moby -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the bounce of a health pickup: picks a random velocity, up to ten times,
 * until its fall reaches a floor that is flat enough, and stores the fall height.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_19D068.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int unk_0C;
    struct Moby *moby;              /* 0x10 */
    int type;                       /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

typedef struct PowerupData {
    char pad_00[0x34];
    VEC3 velocity;                  /* 0x34 */
    float fallen;                   /* 0x40 */
    char pad_44[0xC];
    float fallHeight;               /* 0x50 */
} PowerupData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    PowerupData *data;              /* 0x54 */
    char pad_58[0x18];
    float fallTimer;                /* 0x70 */
} Moby;

extern int rand(void);
extern int MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(float *outTime, VEC3 *outPos,
    CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *velocity, const VEC3 *gravity, float start, float end,
    int flags, int mask);

/* Random value from base up to base + spread. */
static __inline__ float RandomSpread(float base, float spread)
{
    return (float)rand() * 4.656612873077393e-10f * spread + base;
}

/* Random whole number below n. */
static __inline__ int RandomBelow(int n)
{
    return rand() % n;
}

void PowerupHealthVehicle_InitBounce__FP4Moby(Moby *self)
{
    PowerupData *data = self->data;
    int i;

    data->fallHeight = 0.0f;
    for (i = 0; i < 10; i++) {
        data->velocity.y = RandomSpread(2.0f, 3.0f);
        data->velocity.x = RandomSpread(0.5f, 0.5f);
        data->velocity.z = RandomSpread(0.5f, 0.5f);
        if (RandomBelow(2)) {
            data->velocity.x = -data->velocity.x;
        }
        if (RandomBelow(2)) {
            data->velocity.z = -data->velocity.z;
        }
        data->fallen = 0.0f;
        {
            VEC3 hit;
            CollSurfaceInfo info;
            VEC3 gravity = { 0.0f, -9.8f, 0.0f };
            float time;

            if (MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(&time, &hit, &info,
                    &self->pos, &data->velocity, &gravity, 0.0f, 2.0f, 0x4028, 0x4000)
                && info.normal.y >= 0.7f) {
                data->fallHeight = self->pos.y - hit.y;
                break;
            }
        }
    }
    self->fallTimer = 0.0f;
    self->mode = 1;
}
