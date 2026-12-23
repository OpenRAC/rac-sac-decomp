/* Level10UberDoorLogic_CheckGunsKilled__FP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether none of the turrets listed by the door's gun group is active.
 */

typedef struct Moby Moby;

typedef struct DoorLogicParams {
    char pad_00[8];
    Moby *guns;                     /* 0x08 */
} DoorLogicParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45, member count of a group */
    char pad_46[0xE];
    void *params;                   /* 0x54, member list of a group */
};

extern int Level08Turret_IsActive__FP4Moby(Moby *self);

static __inline__ Moby **GetMember(const Moby *group, int index)
{
    return &((Moby **)group->params)[index];
}

int Level10UberDoorLogic_CheckGunsKilled__FP4Moby(Moby *self)
{
    DoorLogicParams *params = self->params;
    int i;

    for (i = 0; i < params->guns->mode; i++) {
        Moby *gun = *GetMember(params->guns, i);

        if (gun != 0 && Level08Turret_IsActive__FP4Moby(gun))
            return 0;
    }
    return 1;
}
