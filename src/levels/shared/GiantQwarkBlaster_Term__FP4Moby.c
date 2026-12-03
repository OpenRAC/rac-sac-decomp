struct CubicLaserTroupe;

struct Moby {
    unsigned char reserved[0x58];
    unsigned char *data;
};

extern void CubicLaser_TroupeDestroy__FP16CubicLaserTroupe(struct CubicLaserTroupe *troupe);

void GiantQwarkBlaster_Term__FP4Moby(struct Moby *moby)
{
    CubicLaser_TroupeDestroy__FP16CubicLaserTroupe((struct CubicLaserTroupe *)(moby->data + 0x34));
}
