/* __12AglMovieBase -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor: sets the default rates and clears the state.
 */
struct AglMovieBase {
    unsigned char field0;
    unsigned char reserved1[0xFF];
    unsigned int field100;
    unsigned int field104;
    float field108;
    float field10C;
    const void *field110;
};

extern const unsigned char _vt$12AglMovieBase[];

struct AglMovieBase *__12AglMovieBase(struct AglMovieBase *self)
{
    self->field110 = _vt$12AglMovieBase;
    self->field104 = 2;
    self->field100 = 0;
    self->field108 = 1.0f;
    self->field10C = 1.0f;
    self->field0 = 0;
    return self;
}
