/* EnemyVan_Init__FP4Moby -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares an enemy van that has both of its links: sets up the vehicle, puts it on the
 * floor and turns it to its direction of travel.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Vehicle {
    VEC3 forward;                   /* 0x00 */
    char pad_0C[0x8C];
    VEC3 position;                  /* 0x98 */
    unsigned char unk_A4;           /* 0xA4 */
    char pad_A5[3];
    float unk_A8;                   /* 0xA8 */
} Vehicle;

typedef struct VanParams {
    void *link_00;                  /* 0x00 */
    void *link_04;                  /* 0x04 */
} VanParams;

typedef struct Moby {
    VEC3 left;                      /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    VanParams *params;              /* 0x54 */
    Vehicle *state;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x10];
    unsigned int unk_78_0 : 16;     /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
} Moby;

extern void Vehicle_Init__FP7Vehicle(Vehicle *vehicle);
extern void EnemyVan_ClampToFloor__FP4VEC3fT0(VEC3 *pos, float height, VEC3 *forward);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward,
                                                  const VEC3 *upHint, const VEC3 *leftHint);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int EnemyVan_Init__FP4Moby(Moby *self)
{
    VanParams *params = self->params;
    Vehicle *vehicle = self->state;

    self->unk_78_16 = 2;
    if (params->link_00 == 0)
        return 0;
    if (params->link_04 == 0)
        return 0;
    Vehicle_Init__FP7Vehicle(vehicle);
    vehicle->unk_A4 = 1;
    vehicle->unk_A8 = 4.0f;
    self->flags |= 0x20;
    EnemyVan_ClampToFloor__FP4VEC3fT0(&self->pos, 0.2f, &vehicle->forward);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(&self->left, &self->up, &vehicle->forward, &self->up,
                                          &self->left);
    CopyVector(&self->forward, &vehicle->forward);
    CopyVector(&vehicle->position, &self->pos);
    return 1;
}
