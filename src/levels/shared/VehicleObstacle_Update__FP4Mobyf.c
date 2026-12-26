/* VehicleObstacle_Update__FP4Mobyf -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the collision attributes of the obstacle, runs the logic of its
 * type and stores the attributes in its entry of the dynamic grid.
 */

typedef struct {
    char pad_00[0xC];
    int field_0C; /* 0x0C */
    int field_10; /* 0x10 */
    int field_14; /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms; /* 0x04 */
    char pad_08[0x43];
    unsigned char field_4B; /* 0x4B */
} MobyType;

typedef struct {
    unsigned short index; /* 0x00 */
    unsigned char kind;   /* 0x02 */
    unsigned char grid;   /* 0x03 */
} WorldGridIntersectResult;

typedef struct {
    char pad_00[8];
    unsigned short attributes; /* 0x08 */
    char pad_0A[6];
} WorldGridEntry;

typedef struct {
    char pad_00[0x64];
    WorldGridEntry *entries; /* 0x64 */
} WorldGrid;

typedef struct {
    char pad_00[0x1B4];
    WorldGridIntersectResult link; /* 0x1B4 */
} ObstacleState;

typedef struct {
    char pad_00[0x40];
    MobyType *type;       /* 0x40 */
    unsigned char form;   /* 0x44 */
    unsigned char mode;   /* 0x45 */
    char pad_46[0x12];
    ObstacleState *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;   /* 0x64 */
    char pad_68[0x13];
    unsigned char group;  /* 0x7B */
} Moby;

extern WorldGrid G_dynaGrid[];

extern int VehicleSection_IsGroupCollidable__Fi(int group);
extern void VehicleObstacle_RunTypeSpecificLogic__FP4Moby(Moby *self);

static __inline__ unsigned int GetAttributes(const Moby *moby)
{
    MobyType *type = moby->type;
    MobyForm *form = &type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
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
    if (type->field_4B == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void SetGridAttributes(WorldGridIntersectResult *link, unsigned int attributes)
{
    if (link->index != 0xFFFF) {
        WorldGridEntry *entries = G_dynaGrid[link->grid].entries;

        if (entries != 0) {
            WorldGridEntry *entry = &entries[link->index];

            entry->attributes = attributes;
        }
    }
}

void VehicleObstacle_Update__FP4Mobyf(Moby *self, float dt)
{
    ObstacleState *state = self->state;
    unsigned int attributes = GetAttributes(self);
    int collidable = VehicleSection_IsGroupCollidable__Fi(self->group);

    if (self->mode == 1 || !collidable) {
        attributes |= 8;
    } else if (self->mode == 2) {
        attributes |= 0x2010;
    }
    VehicleObstacle_RunTypeSpecificLogic__FP4Moby(self);
    SetGridAttributes(&state->link, attributes);
}
