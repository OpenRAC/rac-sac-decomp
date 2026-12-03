struct Moby {
    unsigned char reserved[0x58];
    int *count;
};
extern unsigned char D_L05_203550;

int NinjaSpawner_Init__FP4Moby(struct Moby *spawner)
{
    *spawner->count = 0;
    D_L05_203550 = 0;
    return 1;
}
