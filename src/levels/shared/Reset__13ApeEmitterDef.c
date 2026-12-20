/* Reset__13ApeEmitterDef -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets an emitter definition to its default state: zeroed bounds and
 * position, cleared flags, and null property and container references.
 */

extern void Reset__8ApeAABoxRC5AVec3(void *box, void *pt);
extern void *__as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(void *self, void *replacement);
extern void *__as__t10ApeTRefPtr1Z16AglIPtlContainerP16AglIPtlContainer(void *self, void *replacement);
extern float _10AVec3Const$ZERO[];
extern float _10AVec4Const$ZERO[];

void Reset__13ApeEmitterDef(char *self)
{
    float *dst;
    float *src;

    Reset__8ApeAABoxRC5AVec3(self + 0x10, _10AVec3Const$ZERO);
    dst = (float *)(self + 0x30);
    src = _10AVec4Const$ZERO;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    *(int *)(self + 0x60) = 0;
    *(int *)(self + 0x64) = 0;
    self[0x40] = 0;
    *(int *)(self + 0x68) = 0;
    *(int *)(self + 0x6C) = 0;
    __as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(self + 0x70, 0);
    __as__t10ApeTRefPtr1Z16AglIPtlContainerP16AglIPtlContainer(self + 0x74, 0);
}
