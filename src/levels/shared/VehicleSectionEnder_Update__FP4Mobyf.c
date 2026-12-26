/* VehicleSectionEnder_Update__FP4Mobyf -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the end of a vehicle section: waits for the enemies ahead to be gone,
 * then for the vehicle to reach the trigger and to slow down, then ends it.
 */

typedef struct Vehicle Vehicle;

typedef struct {
    short delta;
    short index;
    void (*function)(void *self);
} VirtualEntry;

struct Vehicle {
    char pad_00[0xF0];
    VirtualEntry *vtable; /* 0xF0 */
};

typedef struct Moby Moby;

typedef struct {
    Moby *section; /* 0x00 */
    void *trigger; /* 0x04 */
} SectionEnderParams;

struct Moby {
    char pad_00[0x30];
    float pos[4];             /* 0x30 */
    char pad_40[5];
    unsigned char mode;       /* 0x45 */
    char pad_46[0xE];
    SectionEnderParams *params; /* 0x54 */
    Vehicle *state;           /* 0x58 */
};

extern struct {
    Moby *moby;
} g_cvPMoby;
extern float g_vse_EndingStopSpeed;

extern int VehicleSectionEnder_AnyForwardEnemyActive__Fv(void);
extern void VehicleSection_StartEnd__FP4Moby(Moby *section);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern float ClankVehicle_GetSpeed__FPC4Moby(const Moby *moby);
extern void VehicleSectionEnder_TheEnd__Fv(void);
extern unsigned int PAUSEMODE_SetPauseMode__FUibT1(unsigned int mode, unsigned char a, unsigned char b);

void VehicleSectionEnder_Update__FP4Mobyf(Moby *self, float dt)
{
    SectionEnderParams *params = self->params;

    switch (self->mode) {
    case 1:
        if (!VehicleSectionEnder_AnyForwardEnemyActive__Fv()) {
            VehicleSection_StartEnd__FP4Moby(params->section);
            self->mode = 2;
        }
        break;
    case 2:
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, g_cvPMoby.moby->pos)) {
            Vehicle *vehicle = g_cvPMoby.moby->state;

            vehicle->vtable[1].function((char *)vehicle + vehicle->vtable[1].delta);
            self->mode = 3;
        }
        break;
    case 3:
        if (ClankVehicle_GetSpeed__FPC4Moby(g_cvPMoby.moby) < g_vse_EndingStopSpeed) {
            VehicleSectionEnder_TheEnd__Fv();
        }
        break;
    case 4:
        self->mode = 0;
        PAUSEMODE_SetPauseMode__FUibT1(0x26, 0, 0);
        break;
    }
}
