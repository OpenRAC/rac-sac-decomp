/* UberDoor_CheckMobiesActivate__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether one of the active mobies of the door's group is close enough to
 * open it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x18];
    void *params;                   /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct MobyGroupParams {
    Moby *members[11];              /* 0x00 */
    char pad_2C;
    unsigned char count;            /* 0x2D */
} MobyGroupParams;

typedef struct UberDoorParams {
    char pad_00[0x24];
    Moby *group;                    /* 0x24 */
} UberDoorParams;

extern int UberDoor_CheckActivatePos__FP4MobyPC4VEC3(Moby *self, const VEC3 *position);

static __inline__ unsigned char GetMemberCount(const Moby *group)
{
    return ((MobyGroupParams *)group->params)->count;
}

/* The member at an index, or 0 while it is not active. */
static __inline__ Moby *GetMember(const Moby *group, unsigned char index)
{
    Moby *member = ((MobyGroupParams *)group->params)->members[index];

    return (member->flags & 1) ? member : 0;
}

int UberDoor_CheckMobiesActivate__FP4Moby(Moby *self)
{
    UberDoorParams *params = self->params;
    unsigned int count;
    unsigned int i;

    if (params->group == 0)
        return 0;
    count = GetMemberCount(params->group);
    for (i = 0; i < count; i++) {
        Moby *member = GetMember(params->group, i);

        if (member != 0 && UberDoor_CheckActivatePos__FP4MobyPC4VEC3(self, &member->position))
            return 1;
    }
    return 0;
}
