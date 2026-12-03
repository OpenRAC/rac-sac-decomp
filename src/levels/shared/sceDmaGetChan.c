/* Adapted from the measured sibling routine BACKG_TEXTSTREAMER_GetTextureId__FUi. */

struct SceDmaChannel;

extern volatile struct SceDmaChannel *const D_FE_10A810[10];

volatile struct SceDmaChannel *sceDmaGetChan(unsigned int channel) {
    if (channel >= 10)
        return 0;
    return D_FE_10A810[channel];
}
