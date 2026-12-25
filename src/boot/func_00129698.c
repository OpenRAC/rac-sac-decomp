/* func_00129698 -- 148 bytes.
 *
 * A function of the boot executable at 0x00129698; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the file reader of a Bink movie its ring buffer, the size of the file
 * and an optional simulated data rate. Rounds the buffer size down to
 * 4096-byte blocks, sets both ring positions to the start and marks the ring
 * as empty. Interrupts are disabled while the fields change.
 *
 * The state and the counters of the reader are volatile because the
 * completion handler of the reads changes them at interrupt time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB19D8.c.
 */

typedef struct BinkIo BinkIo;
typedef struct ReadRequest ReadRequest;

struct ReadRequest {
    volatile int state;
    volatile int result;
    int offset;
    unsigned int size;
    void *destination;
    BinkIo *reader;
    int file;
    void (*complete)(ReadRequest *request);
    ReadRequest *volatile previous;
    ReadRequest *volatile next;
};

struct BinkIo {
    unsigned char callbacks[0x20];
    volatile unsigned int failed;
    volatile unsigned int reading;
    volatile unsigned int bytes_read;
    volatile unsigned int working;
    volatile unsigned int total_time;
    volatile unsigned int foreground_time;
    volatile unsigned int idle_time;
    volatile unsigned int working_time;
    volatile unsigned int buffer_size;
    volatile unsigned int peak;
    volatile unsigned int capacity;
    volatile unsigned int available;
    volatile unsigned int suspended;
    volatile unsigned int file_position;
    unsigned int position;
    unsigned char *read_at;
    volatile unsigned int space;
    unsigned char *start;
    unsigned char *end;
    unsigned char *fill_at;
    unsigned int file_start;
    unsigned int file_size;
    unsigned int simulated_rate;
    int delay;
    unsigned int read_while_working;
    unsigned int read_started;
    ReadRequest request;
    unsigned char fieldsB0[0x94];
};

extern int func_0019A4F0(void);
extern int func_0019A540(void);

void func_00129698(BinkIo *io, void *buffer, unsigned int size, unsigned int file_size, unsigned int simulate)
{
    int enabled = func_0019A4F0();

    size = size / 4096 * 4096;
    io->space = size;
    io->buffer_size = size;
    io->file_size = file_size;
    io->end = (unsigned char *)buffer + size;
    io->read_at = buffer;
    io->fill_at = buffer;
    io->start = buffer;
    io->available = 0;
    io->simulated_rate = simulate;
    if (enabled)
        func_0019A540();
}
