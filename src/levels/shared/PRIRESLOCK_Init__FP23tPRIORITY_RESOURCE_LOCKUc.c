/* Clear the resource lock and install its priority byte. */

struct PriorityResourceLock {
    unsigned char fields[10];
    unsigned char priority;
};

extern void *memset(void *destination, int value, unsigned int bytes);

struct PriorityResourceLock *PRIRESLOCK_Init__FP23tPRIORITY_RESOURCE_LOCKUc(
    struct PriorityResourceLock *lock, unsigned char priority)
{
    struct PriorityResourceLock *result = memset(lock, 0, sizeof(*lock));

    lock->priority = priority;
    return result;
}
