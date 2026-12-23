/* ClankVehicle_Collision__FP4MobyPb -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the shared vehicle collision while the vehicle's own collision entry is
 * marked as ignored.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float unk_3C;                   /* 0x3C */
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct VehicleConfig VehicleConfig;

typedef struct CollisionLink {
    char pad_00[0xC];
    unsigned short attributes;      /* 0x0C */
    char pad_0E[0xA];
} CollisionLink;

typedef struct ClankVehicleState {
    char pad_00[0xD4];
    CollisionLink link;             /* 0xD4 */
    const VehicleConfig *config;    /* 0xEC */
} ClankVehicleState;

extern int Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(Moby *m, const VehicleConfig *c, unsigned char *hit);

static __inline__ void Ignore(CollisionLink *link)
{
    link->attributes |= 8;
}

static __inline__ void Restore(CollisionLink *link)
{
    link->attributes &= ~8;
}

int ClankVehicle_Collision__FP4MobyPb(Moby *self, unsigned char *hit)
{
    ClankVehicleState *state = self->state;
    int result;

    Ignore(&state->link);
    result = Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(self, state->config, hit);
    Restore(&state->link);
    return result;
}
