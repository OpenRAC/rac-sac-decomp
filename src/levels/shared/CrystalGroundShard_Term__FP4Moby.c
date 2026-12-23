/* CrystalGroundShard_Term__FP4Moby -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a crystal shard out of the world grid and breaks it: plays the sound and
 * throws debris at three heights along the shard.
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

typedef struct Moby {
    VEC4 row[4];                    /* 0x00, the last one is the position */
    char pad_40[0x18];
    void *state;                    /* 0x58 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct CrystalGroundShardState {
    char pad_00[0x78];
    WorldGridTransientLink link;    /* 0x78 */
} CrystalGroundShardState;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char data[8];          /* 0x00 */
} SOUND_ASSET_HANDLE;

typedef struct DEBRIS_PlaneEmitter {
    VEC3 position;                  /* 0x00 */
    VEC3 velocity;                  /* 0x0C */
    const void *config;             /* 0x18 */
    int unk_1C;                     /* 0x1C */
    float scale;                    /* 0x20 */
    float planeHeight;              /* 0x24 */
    const void *planeConfig;        /* 0x28 */
} DEBRIS_PlaneEmitter;

extern const char D_L03_002D6DB8[];
extern const char D_L03_002D6D80[];
extern const SOUND_ASSET_HANDLE D_L03_003DA630;
extern float D_L03_00295430;        /* debris system number */

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance,
    unsigned char c, int d);
extern void EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(int system,
                                                        const DEBRIS_PlaneEmitter *emitter,
                                                        int count, float a, float b);

static __inline__ void RemoveTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *direction, float amount)
{
    out->x = base->x + direction->x * amount;
    out->y = base->y + direction->y * amount;
    out->z = base->z + direction->z * amount;
}

void CrystalGroundShard_Term__FP4Moby(Moby *self)
{
    CrystalGroundShardState *state = self->state;
    DEBRIS_PlaneEmitter emitter;

    RemoveTransient(&state->link);
    emitter.planeConfig = D_L03_002D6D80;
    emitter.planeHeight = self->row[3].y;
    emitter.scale = 1.0f;
    emitter.config = D_L03_002D6DB8;
    emitter.unk_1C = 0;
    emitter.velocity.x = 0.0f;
    emitter.velocity.y = 0.0f;
    emitter.velocity.z = 0.0f;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA630, 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
    AddScaled(&emitter.position, &self->row[3], &self->row[1], 0.165f);
    EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(D_L03_00295430, &emitter, 1, 0.0f, 0.0f);
    AddScaled(&emitter.position, &self->row[3], &self->row[1], 0.33f);
    EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(D_L03_00295430, &emitter, 1, 0.0f, 0.0f);
    AddScaled(&emitter.position, &self->row[3], &self->row[1], 0.55f);
    EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(D_L03_00295430, &emitter, 1, 0.0f, 0.0f);
}
