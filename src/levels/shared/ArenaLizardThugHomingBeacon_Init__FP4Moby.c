/* ArenaLizardThugHomingBeacon_Init__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the beacon's content, clears its velocity, lifts the beacon a little
 * and starts its lifetime of 30 seconds.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

extern const char _vt$34ArenaLizardThugHomingBeaconContent[];

typedef struct HomingBeaconContent {
    struct Moby *owner;             /* 0x00 */
    const void *vtable;             /* 0x04 */
    VEC3 velocity;                  /* 0x08 */
} HomingBeaconContent;

typedef struct Moby {
    char pad_00[0x34];
    float height;                   /* 0x34 */
    char pad_38[0xD];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    HomingBeaconContent *content;   /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

static __inline__ HomingBeaconContent *Construct(HomingBeaconContent *content)
{
    if (content != 0) {
        content->vtable = _vt$34ArenaLizardThugHomingBeaconContent;
    }
    return content;
}

static __inline__ void Clear(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

int ArenaLizardThugHomingBeacon_Init__FP4Moby(Moby *self)
{
    HomingBeaconContent *content = Construct(self->content);

    Clear(&content->velocity);
    self->mode = 1;
    self->height += 0.75f;
    self->timer = 30.0f;
    return 1;
}
