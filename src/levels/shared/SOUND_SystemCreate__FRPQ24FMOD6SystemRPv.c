/* SOUND_SystemCreate__FRPQ24FMOD6SystemRPv -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the sound modules of the I/O processor, gives FMOD its memory pool, then
 * creates and initializes the FMOD system. A library version that differs from the
 * compiled one only causes a warning. Returns the FMOD result code.
 * The results of the two module loads and of the memory set-up are not used.
 */

#define SOUND_POOL_SIZE 0x91000
#define FMOD_COMPILED_VERSION 0x42400

typedef struct FMOD_System FMOD_System;

extern int apePs2LoadIrx__FPCciT0(const char *name, int argc, const char *argv);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern int FMOD_Memory_Initialize(void *memory, int length, void *alloc, void *realloc, void *free, unsigned int memTypeFlags);
extern int FMOD_System_Create(FMOD_System **system);
extern int getVersion__Q24FMOD6SystemPUi(FMOD_System *self, unsigned int *version);
extern int init__Q24FMOD6SystemiUiPv(FMOD_System *self, int maxChannels, unsigned int flags, void *driverData);
extern const char D_FE_00117258[];
extern const char D_FE_00117268[];
extern const char D_FE_001172D0[];

int SOUND_SystemCreate__FRPQ24FMOD6SystemRPv(FMOD_System **system, void **memory)
{
    int result;

    apePs2LoadIrx__FPCciT0(D_FE_00117258, 0, 0);
    apePs2LoadIrx__FPCciT0(D_FE_00117268, 0, 0);
    *memory = _Alloc__6ApeMemUi10ApeMemPooli(SOUND_POOL_SIZE, 1, 0x10);
    FMOD_Memory_Initialize(*memory, SOUND_POOL_SIZE, 0, 0, 0, 0);
    result = FMOD_System_Create(system);
    if (result == 0) {
        unsigned int version;

        if (getVersion__Q24FMOD6SystemPUi(*system, &version) != 0 || version != FMOD_COMPILED_VERSION) {
            Warn__6ApeLogPCce(D_FE_001172D0, FMOD_COMPILED_VERSION, version);
        }
        result = init__Q24FMOD6SystemiUiPv(*system, 0x40, 0xB0004, 0);
    }
    return result;
}
