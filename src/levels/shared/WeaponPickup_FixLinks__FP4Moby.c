/* Forward the operation to the existing handler. */

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(void *);

unsigned int WeaponPickup_FixLinks__FP4Moby(int argument1)
{
    return MOBY_InitTriggerLink__FP11TriggerLink((int *)(*(int *)(argument1 + 0x54) + 0x18));
}
