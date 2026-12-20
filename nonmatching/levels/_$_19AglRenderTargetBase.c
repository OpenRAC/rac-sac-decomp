/* _$_19AglRenderTargetBase -- 152 bytes. FE.REL 0x07B1D0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x56; 5 of 38 words differ.
 * The destructor body is otherwise identical. Retail keeps the secondary
 * object pointer in the second argument register and uses a branch-likely
 * with the next instruction in its slot, while the attempt keeps it in the
 * third argument register with an ordinary branch and an extra copy.
 * Register allocation and branch-likely selection class.
 *
 * Destructor for the render-target base. It installs the base vtable,
 * releases the attached object through its virtual slots, decrements the
 * post-process effect handler count, tears down the secondary object
 * through its virtual slot, clears the pointer, and calls the base
 * destructor.
 *
 * Reopen by reading the secondary pointer from the object field inside the
 * guarded test and using it directly as the second argument of the virtual
 * call, with no separate local, so the test and the call share one register
 * and the compiler may pick the branch-likely form.
 */
extern char _vt$19AglRenderTargetBase[];
extern unsigned char _18AglPostProcMgrBase$s_numOfFxHandlers;

extern void _$_10ApeBaseObj(char *self, int in_charge);

void _$_19AglRenderTargetBase(char *self, int in_charge)
{
    char *p;
    char *vt;
    char *q;
    char *qvt;

    *(char **)(self + 0x0C) = _vt$19AglRenderTargetBase;
    p = *(char **)(self + 0xF8);
    if (p != 0) {
        vt = *(char **)(p + 0x17D4);
        ((void (*)(void *, int))*(void **)(vt + 0x1C))(p + *(short *)(vt + 0x18), 3);
    }
    _18AglPostProcMgrBase$s_numOfFxHandlers--;
    q = *(char **)(self + 0xE4);
    if (q != 0) {
        qvt = *(char **)(q + 0x0C);
        ((void (*)(void *, void *))*(void **)(qvt + 0x14))(q + *(short *)(qvt + 0x10), q);
    }
    *(char **)(self + 0xE4) = 0;
    _$_10ApeBaseObj(self, in_charge);
}
