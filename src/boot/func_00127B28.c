/* func_00127B28 -- 564 bytes.
 *
 * Fills a memory area with one 16-bit value; the count is in halfwords. An
 * odd start address is allowed: the value is rotated for it.
 *
 * One variable, end, holds three values one after the other: how far the target is
 * past a boundary, the number of bytes up to the next one, and the address where
 * a loop stops. The retail code keeps them all in $t0, and no form with a
 * variable for each value matches.
 *
 * SYSTEM BLOCK: the quadword stores and the unaligned store of a word are
 * statements of their own. The retail code never moves a quadword store into the
 * slot of a branch, and it stores the word without the sign extension that the
 * compiler puts in front of its own word stores; docs/system-blocks.md has the
 * evidence.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/radmemset16.c.
 */

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    unsigned long value;
} __attribute__((packed)) UnalignedLong;

/* A quadword from two 64-bit registers. */
static __inline__ u128 EePcpyld(unsigned long high, unsigned long low)
{
    u128 result;

    __asm__("pcpyld %0,%1,%2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

/* Stores one quadword. */
static __inline__ void EeStoreQuad(void *to, int offset, u128 value)
{
    __asm__("sq %1,%0" : "=m"(*(u128 *)((char *)to + offset)) : "r"(value));
}

/* Stores the low word of a register at any address. */
static __inline__ void EeStoreWordUnaligned(void *to, unsigned long value)
{
    __asm__("swl %1,3(%0)\n\tswr %1,0(%0)" : : "r"(to), "r"(value) : "memory");
}

void func_00127B28(void *destination, int value, unsigned int count)
{
    unsigned char *dst = destination;
    unsigned int word = value & 0xFFFF;
    unsigned long pattern;
    unsigned int end; /* an address */
    u128 quad;

    count *= 2;
    word |= word << 16;
    pattern = word;
    if (count < 15) {
        if (count & 4) {
            count -= 4;
            EeStoreWordUnaligned(dst, pattern);
            dst += 4;
        }
        if (count & 8) {
            pattern |= pattern << 32;
            ((UnalignedLong *)dst)->value = pattern;
            dst += 8;
            count -= 8;
        }
        if (count == 2) {
            dst[0] = pattern;
            dst[1] = pattern >> 8;
        }
        return;
    }

    pattern |= pattern << 32;
    if ((unsigned int)dst & 15) {
        end = (unsigned int)dst & 3;
        if (end != 0) {
            end = 4 - end;
            count -= end;
            end += (unsigned int)dst;
            do {
                *dst++ = pattern;
                pattern = pattern >> 8 | pattern << 56;
            } while ((unsigned int)dst != end);
        }
        if ((unsigned int)dst & 4) {
            *(unsigned int *)dst = pattern;
            dst += 4;
            count -= 4;
        }
        if ((unsigned int)dst & 8) {
            *(unsigned long *)dst = pattern;
            dst += 8;
            count -= 8;
        }
    }

    quad = EePcpyld(pattern, pattern);
    if (count >= 512) {
        end = (unsigned int)dst + (count & ~127u);
        count &= 127;
        do {
            EeStoreQuad(dst, 0, quad);
            EeStoreQuad(dst, 16, quad);
            EeStoreQuad(dst, 32, quad);
            EeStoreQuad(dst, 48, quad);
            EeStoreQuad(dst, 64, quad);
            EeStoreQuad(dst, 80, quad);
            EeStoreQuad(dst, 96, quad);
            EeStoreQuad(dst, 112, quad);
            dst += 128;
        } while ((unsigned int)dst != end);
    }
    end = (unsigned int)dst + (count & ~63u);
    count &= 63;
    while ((unsigned int)dst != end) {
        EeStoreQuad(dst, 0, quad);
        EeStoreQuad(dst, 16, quad);
        EeStoreQuad(dst, 32, quad);
        EeStoreQuad(dst, 48, quad);
        dst += 64;
    }
    if (count & 32) {
        EeStoreQuad(dst, 0, quad);
        EeStoreQuad(dst, 16, quad);
        count -= 32;
        dst += 32;
    }
    if (count & 16) {
        EeStoreQuad(dst, 0, quad);
        count -= 16;
        dst += 16;
    }
    if (count & 8) {
        *(unsigned long *)dst = pattern;
        dst += 8;
        count -= 8;
    }
    if (count & 4) {
        *(unsigned int *)dst = pattern;
        dst += 4;
        count -= 4;
    }
    if (count == 0)
        return;
    switch (count) {
    default:
        *(unsigned short *)dst = pattern;
        dst[2] = pattern;
        break;
    case 1:
        dst[0] = pattern;
        break;
    case 2:
        *(unsigned short *)dst = pattern;
        break;
    }
}
