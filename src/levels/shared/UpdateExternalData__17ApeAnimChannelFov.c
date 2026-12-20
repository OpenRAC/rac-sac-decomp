/* UpdateExternalData__17ApeAnimChannelFov -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the channel's pending flag at 0x0C is set, asks the attached
 * descriptor for a value through its callback, stores it into the
 * associated camera object at 0x150, and clears the flag.
 */

extern void *ApeBaseObjCast__H1Z17ApeCameraInstance_Pv15ApeEBaseObjType_PX01(void *obj, int type);

void UpdateExternalData__17ApeAnimChannelFov(void *self)
{
    char *s = (char *)self;
    char *obj;
    char *desc;
    void (*fn)(void *, float *);
    float value;

    if (*(unsigned char *)(s + 0x0C)) {
        obj = (char *)ApeBaseObjCast__H1Z17ApeCameraInstance_Pv15ApeEBaseObjType_PX01(*(void **)(s + 0x34), 9);
        desc = *(char **)(s + 0x2C);
        fn = *(void (**)(void *, float *))(desc + 0x1C);
        fn(s + *(short *)(desc + 0x18), &value);
        *(float *)(obj + 0x150) = value;
        s[0x0C] = 0;
    }
}
