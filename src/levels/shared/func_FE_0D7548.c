/* func_FE_0D7548 -- 920 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Executes one call frame instruction of the exception unwinder and returns the
 * address of the next one (execute_cfa_insn of the compiler runtime).
 */

/* libgcc frame.o: execute_cfa_insn, after GCC's gcc/frame.c (GPL-2.0-or-later
   with the libgcc linking exception). */

typedef struct cie_info {
    char *augmentation;             /* 0x00 */
    void *eh_ptr;                   /* 0x04 */
    int code_align;                 /* 0x08 */
    int data_align;                 /* 0x0C */
    unsigned int ra_column;         /* 0x10 */
} cie_info;

typedef struct frame_state {
    void *cfa;                      /* 0x000 */
    void *eh_ptr;                   /* 0x004 */
    long cfa_offset;                /* 0x008 */
    long args_size;                 /* 0x010 */
    long reg_or_offset[80];         /* 0x018 */
    unsigned short cfa_reg;         /* 0x298 */
    unsigned short retaddr_column;  /* 0x29A */
    char saved[80];                 /* 0x29C */
} frame_state;

typedef struct frame_state_internal {
    frame_state s;                  /* 0x000 */
    struct frame_state_internal *saved_state; /* 0x2F0 */
} frame_state_internal;

typedef union unaligned {
    void *p;
    unsigned b2 __attribute__((mode(HI)));
    unsigned b4 __attribute__((mode(SI)));
} __attribute__((packed)) unaligned;

enum { REG_UNSAVED, REG_SAVED_OFFSET, REG_SAVED_REG };

enum {
    DW_CFA_advance_loc = 0x40,
    DW_CFA_offset = 0x80,
    DW_CFA_restore = 0xC0,
    DW_CFA_nop = 0x00,
    DW_CFA_set_loc = 0x01,
    DW_CFA_advance_loc1 = 0x02,
    DW_CFA_advance_loc2 = 0x03,
    DW_CFA_advance_loc4 = 0x04,
    DW_CFA_offset_extended = 0x05,
    DW_CFA_restore_extended = 0x06,
    DW_CFA_undefined = 0x07,
    DW_CFA_same_value = 0x08,
    DW_CFA_register = 0x09,
    DW_CFA_remember_state = 0x0A,
    DW_CFA_restore_state = 0x0B,
    DW_CFA_def_cfa = 0x0C,
    DW_CFA_def_cfa_register = 0x0D,
    DW_CFA_def_cfa_offset = 0x0E,
    DW_CFA_GNU_window_save = 0x2D,
    DW_CFA_GNU_args_size = 0x2E
};

extern void *func_FE_0D6D48(unsigned char *p, void *value);
extern void *malloc(unsigned int size);
extern void free(void *ptr);
extern void *memcpy(void *d, const void *s, unsigned int n);
extern void abort(void) __attribute__((noreturn));

static __inline__ void *read_pointer(void *p)
{
    return ((unaligned *)p)->p;
}

static __inline__ unsigned int read_1byte(void *p)
{
    return *(unsigned char *)p;
}

static __inline__ unsigned int read_2byte(void *p)
{
    return ((unaligned *)p)->b2;
}

static __inline__ unsigned int read_4byte(void *p)
{
    return ((unaligned *)p)->b4;
}

void *func_FE_0D7548(void *p, frame_state_internal *state, cie_info *info, void **pc)
{
    unsigned int insn = *(unsigned char *)p++;
    unsigned int reg;
    int offset;

    if (insn & DW_CFA_advance_loc) {
        *pc += (insn & 0x3F) * info->code_align;
    } else if (insn & DW_CFA_offset) {
        reg = insn & 0x3F;
        p = func_FE_0D6D48(p, &offset);
        offset *= info->data_align;
        state->s.saved[reg] = REG_SAVED_OFFSET;
        state->s.reg_or_offset[reg] = offset;
    } else if (insn & DW_CFA_restore) {
        reg = insn & 0x3F;
        state->s.saved[reg] = REG_UNSAVED;
    } else switch (insn) {
    case DW_CFA_set_loc:
        *pc = read_pointer(p);
        p += sizeof(void *);
        break;
    case DW_CFA_advance_loc1:
        *pc += read_1byte(p);
        p += 1;
        break;
    case DW_CFA_advance_loc2:
        *pc += read_2byte(p);
        p += 2;
        break;
    case DW_CFA_advance_loc4:
        *pc += read_4byte(p);
        p += 4;
        break;
    case DW_CFA_offset_extended:
        p = func_FE_0D6D48(p, &reg);
        p = func_FE_0D6D48(p, &offset);
        offset *= info->data_align;
        state->s.saved[reg] = REG_SAVED_OFFSET;
        state->s.reg_or_offset[reg] = offset;
        break;
    case DW_CFA_restore_extended:
        p = func_FE_0D6D48(p, &reg);
        state->s.saved[reg] = REG_UNSAVED;
        break;
    case DW_CFA_undefined:
    case DW_CFA_same_value:
    case DW_CFA_nop:
        break;
    case DW_CFA_register: {
        unsigned int reg2;

        p = func_FE_0D6D48(p, &reg);
        p = func_FE_0D6D48(p, &reg2);
        state->s.saved[reg] = REG_SAVED_REG;
        state->s.reg_or_offset[reg] = reg2;
        break;
    }
    case DW_CFA_def_cfa:
        p = func_FE_0D6D48(p, &reg);
        p = func_FE_0D6D48(p, &offset);
        state->s.cfa_reg = reg;
        state->s.cfa_offset = offset;
        break;
    case DW_CFA_def_cfa_register:
        p = func_FE_0D6D48(p, &reg);
        state->s.cfa_reg = reg;
        break;
    case DW_CFA_def_cfa_offset:
        p = func_FE_0D6D48(p, &offset);
        state->s.cfa_offset = offset;
        break;
    case DW_CFA_remember_state: {
        frame_state_internal *save = (frame_state_internal *)malloc(sizeof(frame_state_internal));

        memcpy(save, state, sizeof(frame_state_internal));
        state->saved_state = save;
        break;
    }
    case DW_CFA_restore_state: {
        frame_state_internal *save = state->saved_state;

        memcpy(state, save, sizeof(frame_state_internal));
        free(save);
        break;
    }
    case DW_CFA_GNU_window_save:
        for (reg = 16; reg < 32; ++reg) {
            state->s.saved[reg] = REG_SAVED_OFFSET;
            state->s.reg_or_offset[reg] = (reg - 16) * sizeof(void *);
        }
        break;
    case DW_CFA_GNU_args_size:
        p = func_FE_0D6D48(p, &offset);
        state->s.args_size = offset;
        break;
    default:
        abort();
    }
    return p;
}
