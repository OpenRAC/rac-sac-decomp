/* func_00113B68 -- 192 bytes.
 *
 * Starts the sound library: allocates its memory block, creates the system,
 * checks that the version of the library is the expected one, and starts the
 * system with 64 channels. Returns 0 or the error code of the library. When the
 * call that reads the version fails, the retail code prints the message too, with
 * a version that was never set.
 */

#define MEMORY_SIZE 0x91000
#define LIBRARY_VERSION 0x42400
#define CHANNEL_COUNT 64
#define START_FLAGS 0xB0004

extern const char D_001FB8F8[];     /* "FMOD version mismatch (compiled: 0x%08x, runtime: 0x%08x)" */
extern void *func_001877D8(unsigned int size);
extern int func_00133208(void *block, int size, void *allocate, void *reallocate, void *release, void *type);
extern int func_00133368(void **system);
extern int func_0013A130(void *system, unsigned int *version);
extern int func_00186368(const char *format, ...);
extern int func_00139C70(void *system, int channelCount, unsigned int flags, void *extra);

int func_00113B68(void **system, void **memory)
{
    unsigned int version;
    int result;

    *memory = func_001877D8(MEMORY_SIZE);
    func_00133208(*memory, MEMORY_SIZE, 0, 0, 0, 0);
    result = func_00133368(system);
    if (result == 0) {
        if (func_0013A130(*system, &version) != 0 || version != LIBRARY_VERSION) {
            func_00186368(D_001FB8F8, LIBRARY_VERSION, version);
        }
        result = func_00139C70(*system, CHANNEL_COUNT, START_FLAGS, 0);
    }
    return result;
}
