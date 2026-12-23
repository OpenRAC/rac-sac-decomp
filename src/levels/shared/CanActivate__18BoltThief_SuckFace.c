/* CanActivate__18BoltThief_SuckFace -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the suck-face action can start: the agent must not be
 * blocked or in mode 2, and the distance must be below the limit.
 */

typedef struct BoltThief_SuckFace BoltThief_SuckFace;

struct SuckFaceSub {
    unsigned char pad_00[0x3D];
    unsigned char blocked;
};

struct SuckFaceAgent {
    unsigned char pad_00[0x45];
    unsigned char mode;
    unsigned char pad_46[0x54 - 0x46];
    struct SuckFaceSub *sub;
};

struct SuckFaceOwner {
    unsigned char pad_00[0x10];
    struct SuckFaceAgent *agent;
};

struct BoltThief_SuckFace {
    unsigned char pad_00[4];
    struct SuckFaceOwner *owner;
    unsigned char pad_08[8];
    float limit;
    float dist;
};

int CanActivate__18BoltThief_SuckFace(BoltThief_SuckFace *self)
{
    struct SuckFaceAgent *agent = self->owner->agent;
    int ok = 0;

    if (agent->sub->blocked == 0 && agent->mode != 2) {
        if (self->limit > self->dist) ok = 1;
    }
    return ok;
}
