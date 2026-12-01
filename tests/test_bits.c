#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "bits.h"

static int checks = 0;

#define CHECK(cond)                                                  \
    do {                                                             \
        checks++;                                                    \
        if (!(cond)) {                                               \
            printf("FAIL: %s (line %d)\n", #cond, __LINE__);         \
            exit(1);                                                 \
        }                                                            \
    } while (0)

static void test_mask(void)
{
    CHECK(BIT_MASK(0)  == 0x00000001U);
    CHECK(BIT_MASK(5)  == 0x00000020U);
    CHECK(BIT_MASK(31) == 0x80000000U);
}

static void test_set_bit(void)
{
    uint32_t reg = 0x00000005U;

    SET_BIT(reg, 5);
    CHECK(reg == 0x00000025U);       /* bit 5 set, bits 0 and 2 kept */

    SET_BIT(reg, 5);
    CHECK(reg == 0x00000025U);       /* setting twice changes nothing */

    SET_BIT(reg, 31);
    CHECK(reg == 0x80000025U);       /* highest bit works */
}

static void test_clear_bit(void)
{
    uint32_t reg = 0xFFFFFFFFU;

    CLEAR_BIT(reg, 5);
    CHECK(reg == 0xFFFFFFDFU);       /* only bit 5 cleared */

    CLEAR_BIT(reg, 5);
    CHECK(reg == 0xFFFFFFDFU);       /* clearing twice changes nothing */
}

static void test_toggle_bit(void)
{
    uint32_t reg = 0U;

    TOGGLE_BIT(reg, 3);
    CHECK(reg == 0x00000008U);
    TOGGLE_BIT(reg, 3);
    CHECK(reg == 0x00000000U);       /* back to start */
}

static void test_read_bit(void)
{
    uint32_t reg = 0x00000025U;      /* bits 0, 2, 5 are 1 */

    CHECK(READ_BIT(reg, 0) == 1U);
    CHECK(READ_BIT(reg, 1) == 0U);
    CHECK(READ_BIT(reg, 2) == 1U);
    CHECK(READ_BIT(reg, 5) == 1U);
    CHECK(READ_BIT(reg, 6) == 0U);
    CHECK(READ_BIT(reg, 31) == 0U);
}

static void test_other_bits_untouched(void)
{
    uint32_t reg = 0xA5A5A5A5U;
    uint32_t before = reg;
    int n;

    /* setting then clearing a bit that was 0 must restore the register */
    for (n = 0; n < 32; n++) {
        reg = before;
        if (READ_BIT(reg, n) == 0U) {
            SET_BIT(reg, n);
            CHECK(reg != before);
            CLEAR_BIT(reg, n);
            CHECK(reg == before);
        }
    }
}

int main(void)
{
    test_mask();
    test_set_bit();
    test_clear_bit();
    test_toggle_bit();
    test_read_bit();
    test_other_bits_untouched();

    printf("Bits: all tests passed (%d checks)\n", checks);
    return 0;
}