struct CurveLink;
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(struct CurveLink *link);

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;
};

int HighStakesGBSpawner_Init__FP4Moby(struct Moby *moby)
{
    MOBY_InitCurveLink__FP9CurveLink((struct CurveLink *)moby->link_data);
    return 1;
}
