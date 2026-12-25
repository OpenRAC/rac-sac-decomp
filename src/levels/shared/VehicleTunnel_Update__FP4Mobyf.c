/* VehicleTunnel_Update__FP4Mobyf -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes this tunnel the active one when the player enters it in its section,
 * and releases it once he leaves both of its triggers.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Trigger Trigger;

typedef struct TunnelParams {
    void *section;  /* 0x00 */
    Trigger *enter; /* 0x04 */
    void *curve;    /* 0x08 */
    Trigger *stay;  /* 0x0C */
} TunnelParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x18];
    TunnelParams *params; /* 0x54 */
} Moby;

extern Moby *D_L08_001F0818;
extern void *g_vsPCurrentSection;
extern Moby *g_cvPMoby;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);

void VehicleTunnel_Update__FP4Mobyf(Moby *self, float dt)
{
    TunnelParams *params = self->params;

    if (D_L08_001F0818 == 0 && g_vsPCurrentSection == params->section) {
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->enter, &g_cvPMoby->pos))
            D_L08_001F0818 = self;
    }
    if (self == D_L08_001F0818) {
        const VEC3 *pos = &g_cvPMoby->pos;

        if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->enter, pos)) {
            if (params->stay == 0 || !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->stay, pos))
                D_L08_001F0818 = 0;
        }
    }
}
