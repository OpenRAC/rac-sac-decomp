/* SentryTurret02Shot_Term__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the positional sound of the sentry shot when its flag is set and its
 * sound handle is still valid.
 *
 * Adapted from rac-sac-decomp src/levels/05_giant/ZillaBotWave_Term__FP4Moby.c.
 */

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

struct SentryTurret02Shot_58 {
    unsigned char pad_00[8];
    unsigned int sound_handle;      /* 0x08 */
    unsigned char active;           /* 0x0C */
};

struct SentryTurret02Shot {
    unsigned char pad_00[0x58];
    struct SentryTurret02Shot_58 *field_58;     /* 0x58 */
};

void SentryTurret02Shot_Term__FP4Moby(struct SentryTurret02Shot *object)
{
    struct SentryTurret02Shot_58 *object_1;

    object_1 = object->field_58;
    if (object_1->active != 0) {
        if (SOUND_IsHandleValid__FUi(object_1->sound_handle) != 0) {
            SOUND_StopPositionalSound__FUib(object_1->sound_handle, 0);
        }
    }
}
