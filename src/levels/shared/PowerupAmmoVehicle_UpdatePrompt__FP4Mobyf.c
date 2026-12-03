struct Moby {
    unsigned char reserved[0x70];
    float remaining;
};

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

void PowerupAmmoVehicle_UpdatePrompt__FP4Mobyf(struct Moby *moby, float elapsed)
{
    float remaining = moby->remaining - elapsed;
    moby->remaining = remaining;
    if (remaining <= 0.0f)
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
