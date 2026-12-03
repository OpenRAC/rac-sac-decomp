/* Access the measured fields in this object. */

struct ObjectFields {
    unsigned char reserved0[0x8C];
    unsigned int field8C;
};

extern void ANIM_InitMixer__FP10ANIM_Mixer(int);

unsigned int HUD_InitMoby__FP7HUDMOBY(struct ObjectFields *self)

{
    ANIM_InitMixer__FP10ANIM_Mixer(((int)self));
    self->field8C = 0xffffff;
    return 1;
}
