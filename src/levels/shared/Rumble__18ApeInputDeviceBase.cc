/* Rumble__18ApeInputDeviceBase -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the strength of both rumble motors by their rates and the frame time,
 * and keeps it between 0 and 1.
 */

typedef struct Ape {
    int unk_00;                             /* 0x00 */
    float deltaTime;                        /* 0x04 */
} Ape;

typedef struct ApeInputDeviceBase {
    char pad_00[0x80];
    float rumble[2];                        /* 0x80 */
    float rumbleRate[2];                    /* 0x88 */
    unsigned char rumbleOn;                 /* 0x90 */
} ApeInputDeviceBase;

extern "C" Ape *Inst__3Ape(void);

static __inline__ float Clamp(float v, float lo, float hi)
{
    v = hi <? v;
    v = lo >? v;
    return v;
}

extern "C" void Rumble__18ApeInputDeviceBase(ApeInputDeviceBase *self)
{
    if (self->rumbleOn) {
        self->rumble[0] = Clamp(self->rumble[0] + self->rumbleRate[0] * Inst__3Ape()->deltaTime, 0.0f, 1.0f);
        self->rumble[1] = Clamp(self->rumble[1] + self->rumbleRate[1] * Inst__3Ape()->deltaTime, 0.0f, 1.0f);

    }
}
