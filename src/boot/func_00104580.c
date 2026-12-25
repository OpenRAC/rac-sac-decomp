/* func_00104580 -- 64 bytes.
 *
 * A function of the boot executable at 0x00104580; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructor of a transition object: constructs the base class, installs the
 * method table and sets the factor at 0x68 to 0.5. Returns the object.
 */

typedef struct {
    char pad_00[0x64];
    const void *methods;        /* 0x64 */
    float factor;               /* 0x68 */
} Transition;

extern const char D_001FB748[];
extern Transition *func_00103578(Transition *self);

Transition *func_00104580(Transition *self)
{
    func_00103578(self);
    self->methods = D_001FB748;
    self->factor = 0.5f;
    return self;
}
