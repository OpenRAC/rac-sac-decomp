/* func_00191C28 -- 148 bytes.
 *
 * Wakes a thread from an interrupt handler. When the thread is not the running
 * one, the kernel's own call does it. Else the request goes into a ring of 512
 * entries and the semaphore of the worker thread is signalled. Returns the
 * thread, or -1 when its number is out of range or there is no worker.
 *
 * Behaviour as described in OpenRAC/rac4-decomp, src/core/00127968.c (GPL-3.0).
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
extern int func_00190CA0(int thread);
extern int func_00190D90(int semaphore);

/* Enters the kernel with the number of the call in $3 and returns the result, which the kernel leaves in $2. */
static __inline__ int EeSyscallResult(int number)
{
    int r;

    __asm__ __volatile__("li $3,%1\n\tsyscall\n\tmove %0,$2" : "=r"(r) : "i"(number) : "$2", "$3");
    return r;
}

int func_00191C28(int thread)
{
    int current = EeSyscallResult(CALL_GET_THREAD_ID);
    int index;

    if (current != thread) {
        return func_00190CA0(thread);
    }
    if ((unsigned int)current >= THREAD_COUNT || D_001D0110 == 0) {
        return -1;
    }
    index = D_0028F458.writeIndex & RING_MASK;
    D_0028F458.writeIndex = index + 1;
    D_0028F458.requests[index].kind = 0;
    D_0028F458.requests[index].thread = current;
    func_00190D90(D_0028F450);
    return current;
}
