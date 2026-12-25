/* func_00101330 -- 132 bytes.
 *
 * A function of the boot executable at 0x00101330; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs (first argument nonzero) or destroys the two static objects of its
 * source file inside the program state at D_00206320, when the priority is the
 * default one. The destruction runs in the opposite order.
 */

typedef struct {
    char pad_00000[0x1BEE0];
    char first[0x138];          /* 0x1BEE0 */
    char second[0x6C];          /* 0x1C018 */
} State;

extern State D_00206320;
extern void *func_00101260(void *self);
extern void func_00101288(void *self, int flags);
extern void *func_001012E0(void *self);
extern void func_00101308(void *self, int flags);

static __inline__ void ConstructState(State *self)
{
    func_00101260(self->first);
    func_001012E0(self->second);
}

static __inline__ void DestroyState(State *self)
{
    func_00101308(self->second, 2);
    func_00101288(self->first, 2);
}

void func_00101330(int first, unsigned int second)
{
    if (second == 0xFFFF) {
        if (first)
            ConstructState(&D_00206320);
        else
            DestroyState(&D_00206320);
    }
}
