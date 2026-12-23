/* FIRSTPERSON_CheckEnterState__FP6PLAYERPUi -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player goes into the first person view: the button is held for the
 * first time, the view is not locked and the camera can be used. Consumes the button.
 */

typedef struct FirstPersonFlags {
    unsigned char buttonHeld : 1;
    unsigned char bit_1 : 4;
    unsigned char locked : 1;
} __attribute__((aligned(4))) FirstPersonFlags;

typedef struct PLAYER {
    char pad_000[0x6AC];
    FirstPersonFlags flags;         /* 0x6AC */
} PLAYER;

extern void *CAMERA_GetSystemMatrix__F14CameraSystemID(int system);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

static __inline__ unsigned char IsLocked(const PLAYER *self)
{
    return self->flags.locked;
}

static __inline__ unsigned char IsButtonHeld(const PLAYER *self)
{
    return self->flags.buttonHeld;
}

int FIRSTPERSON_CheckEnterState__FP6PLAYERPUi(PLAYER *self, unsigned int *buttons)
{
    if (IsLocked(self)) {
        return 0;
    }
    if (!(*buttons & 0x800)) {
        self->flags.buttonHeld = 0;
        return 0;
    }
    *buttons &= ~0x800;
    if (IsButtonHeld(self)) {
        return 0;
    }
    self->flags.buttonHeld = 1;
    if (CAMERA_GetSystemMatrix__F14CameraSystemID(0) == 0) {
        return 0;
    }
    HUDSOUND_Play__F9eHUDSOUND(1);
    return 1;
}
