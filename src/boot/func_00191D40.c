/* func_00191D40 -- 152 bytes.
 *
 * Suspends a thread from an interrupt handler. The running thread cannot be
 * suspended there, so that request goes into the queue of 512 entries of the
 * helper thread, whose semaphore is signalled; every other thread goes to the
 * kernel call of func_00190CE0. Returns the thread, or -1 when its number is
 * not below 256 or the helper thread does not exist.
 *
 * Ported from OpenRAC/rac-sac-decomp src/boot/func_00191C28.c.
 */

#define CALL_GET_THREAD_ID -0x2F
#define THREAD_COUNT 0x100
#define RING_MASK 0x1FF

typedef struct WakeRequest {
    unsigned char kind;
    unsigned char thread;
} WakeRequest;

typedef struct WakeRing {
    int readIndex;
    int writeIndex;
    WakeRequest requests[RING_MASK + 1];
} WakeRing;

extern int D_001D0110;
extern int D_0028F450;
extern WakeRing D_0028F458;
extern int func_00190CE0(int thread);
extern int func_00190D90(int semaphore);

/* Enters the kernel with the number of the call in $3 and returns the result, which the kernel leaves in $2. */
static __inline__ int EeSyscallResult(int number)
{
    int r;

    __asm__ __volatile__("li $3,%1\n\tsyscall\n\tmove %0,$2" : "=r"(r) : "i"(number) : "$2", "$3");
    return r;
}

int func_00191D40(int thread)
{
    int current = EeSyscallResult(CALL_GET_THREAD_ID);
    int index;

    if (current != thread) {
        return func_00190CE0(thread);
    }
    if ((unsigned int)current >= THREAD_COUNT || D_001D0110 == 0) {
        return -1;
    }
    index = D_0028F458.writeIndex & RING_MASK;
    D_0028F458.writeIndex = index + 1;
    D_0028F458.requests[index].kind = 2;
    D_0028F458.requests[index].thread = current;
    func_00190D90(D_0028F450);
    return current;
}
