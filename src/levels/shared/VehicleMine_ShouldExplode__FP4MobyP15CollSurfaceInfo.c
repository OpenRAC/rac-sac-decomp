/* VehicleMine_ShouldExplode__FP4MobyP15CollSurfaceInfo -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the mine has hit an obstacle of the kind that it destroys, and damages
 * that obstacle.
 */

struct Moby;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x18];
    int (*damage)(struct Moby *self, float amount, int damageType, int strength, const void *unk_4,
                  const void *unk_5, struct Moby *source);  /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

static __inline__ int IsType(const CollSurfaceInfo *info, int type)
{
    return info->type == type;
}

int VehicleMine_ShouldExplode__FP4MobyP15CollSurfaceInfo(Moby *self, CollSurfaceInfo *info)
{
    if (IsType(info, 2)) {
        Moby *hit = info->moby;

        if (hit->type->id == 0xC469A500 && hit->type->forms[hit->form].id == 0x9980C819) {
            hit->type->damage(hit, 1.0f, 0, 1, 0, 0, self);
            return 1;
        }
    }
    return 0;
}
