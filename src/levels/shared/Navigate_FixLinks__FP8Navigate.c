/* Run the existing handlers in their original order. */

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(void *);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(void *);

void Navigate_FixLinks__FP8Navigate(int argument1)
{
    MOBY_InitTriggerLink__FP11TriggerLink((int *)(argument1 + 0x10));
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(argument1 + 0x18),0);
    MOBY_InitCurveLink__FP9CurveLink((int *)(argument1 + 0x14));
}
