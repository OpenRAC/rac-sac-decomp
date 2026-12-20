/* SOUND_SystemDestroy__FRPQ24FMOD6SystemRPv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes and releases the FMOD system if it exists, then frees the
 * companion block and clears its pointer.
 */

typedef struct FMOD_System FMOD_System;

extern void close__Q24FMOD6System(FMOD_System *self);
extern void release__Q24FMOD6System(FMOD_System *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);

void SOUND_SystemDestroy__FRPQ24FMOD6SystemRPv(FMOD_System **system, void **block)
{
    if (*system != 0) {
        close__Q24FMOD6System(*system);
        release__Q24FMOD6System(*system);
        *system = 0;
    }
    if (*block != 0) {
        _Free__6ApeMemPv10ApeMemPool(*block, 1);
        *block = 0;
    }
}
