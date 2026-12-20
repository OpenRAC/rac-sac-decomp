/* MEMCARDCLIENT_HasQueuedError__Fb -- 92 bytes. FE.REL 0x0677F0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x48; 1 of 23 words differ.
 * Return-value truncation. Retail masks the returned byte to eight bits
 * before returning on the locked path. The attempt returns the saved
 * register as is. Everything else, including the lock calls and the byte
 * load, matches. This is a codegen class difference in how the narrow value
 * is returned.
 *
 * Returns the queued-error byte of the memory card client state. When the
 * argument is set it reads the byte while holding the client mutex through
 * a scoped lock object.
 *
 * Reopen with the state read through a typed client struct whose
 * queued-error member is an unsigned char (instead of a char pointer plus
 * raw offset), and with the lock in an inner scope so the byte is returned
 * after the destructor. Local and return type variants were already tried,
 * so the struct typing is the untried part.
 */
typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

extern char *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);

unsigned char MEMCARDCLIENT_HasQueuedError__Fb(int locked)
{
    MutexTracker lock;
    int queued;

    if (locked != 0) {
        __12MutexTrackeri(&lock, *(int *)D_FE_00108AC8);
        queued = *(unsigned char *)(D_FE_00108AC8 + 0xC8);
        _$_12MutexTracker(&lock, 2);
        return queued;
    }
    return *(unsigned char *)(D_FE_00108AC8 + 0xC8);
}
