/* func_00128A70 -- 440 bytes.
 *
 * A function of the boot executable at 0x00128A70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finishes a background read of a Bink movie. When the request did not
 * succeed it marks the reader as failed. Otherwise it adds the bytes to the
 * counters, advances the ring position, waits as long as the simulated data
 * rate requires, adds the time to the statistics and starts the next read
 * unless the reader is suspended.
 *
 * The state and the counters of the reader are volatile because the
 * completion handler of the reads changes them at interrupt time.
 *
 * In SimulateRate, ticks holds the time that the bytes should take first and then
 * the clock: the retail code has both in $s1, and no form with a variable for each
 * value matches.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB0DB0.c.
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

extern unsigned int func_00126F68(void);
extern unsigned int func_00128670(unsigned int multiplier, unsigned int value, unsigned int divisor);
extern void func_00129280(BinkIo *io);

static __inline__ void SimulateRate(BinkIo *io, unsigned int bytes, unsigned int started)
{
    unsigned int ticks = func_00128670(bytes, 1000, io->simulated_rate);
    unsigned int now = func_00126F68();

    io->delay += ticks - (now - started);
    while (io->delay > 0) {
        do {
            ticks = func_00126F68();
        } while ((int)(ticks - now) < io->delay);
        io->delay -= ticks - now;
        now = ticks;
    }
}

void func_00128A70(ReadRequest *request)
{
    BinkIo *io = request->reader;
    unsigned int elapsed;

    if (request->state != 5) {
        io->reading = 0;
        io->failed = 1;
        return;
    }
    io->bytes_read += request->result;
    io->file_position += request->result;
    io->fill_at += request->result;
    if (io->fill_at >= io->end)
        io->fill_at = io->start;
    io->space -= request->result;
    io->available += request->result;
    if (io->available > io->peak)
        io->peak = io->available;
    if (io->simulated_rate)
        SimulateRate(io, request->result, io->read_started);
    elapsed = func_00126F68() - io->read_started;
    io->read_started = elapsed;
    io->total_time += elapsed;
    if (io->read_while_working || io->working)
        io->working_time += elapsed;
    else
        io->idle_time += elapsed;
    io->reading = 0;
    if (io->suspended == 0)
        func_00129280(io);
}
