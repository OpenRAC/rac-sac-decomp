struct CameraConfig {
    unsigned char reserved[0x13];
    unsigned char remove_immediately;
};

struct Moby {
    unsigned char reserved[0x54];
    const struct CameraConfig *config;
};

extern void LEVEL_DontRespawnMobyImmediate__FP4Moby(struct Moby *moby);

void CutCam2_Term__FP4Moby(struct Moby *moby)
{
    if (moby->config->remove_immediately != 0)
        LEVEL_DontRespawnMobyImmediate__FP4Moby(moby);
}
