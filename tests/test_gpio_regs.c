#include <stdio.h>
#include <stdlib.h>
#include "bits.h"
#include "gpio_regs.h"

static int checks = 0;

#define CHECK(cond)                                                  \
    do {                                                             \
        checks++;                                                    \
        if (!(cond)) {                                               \
            printf("FAIL: %s (line %d)\n", #cond, __LINE__);         \
            exit(1);                                                 \
        }                                                            \
    } while (0)

static void test_layout(void)
{
    CHECK(offsetof(gpio_regs_t, MODER)   == 0x00U);
    CHECK(offsetof(gpio_regs_t, OTYPER)  == 0x04U);
    CHECK(offsetof(gpio_regs_t, OSPEEDR) == 0x08U);
    CHECK(offsetof(gpio_regs_t, PUPDR)   == 0x0CU);
    CHECK(offsetof(gpio_regs_t, IDR)     == 0x10U);
    CHECK(offsetof(gpio_regs_t, ODR)     == 0x14U);
    CHECK(offsetof(gpio_regs_t, BSRR)    == 0x18U);
    CHECK(offsetof(gpio_regs_t, LCKR)    == 0x1CU);
    CHECK(offsetof(gpio_regs_t, AFR)     == 0x20U);
    CHECK(sizeof(gpio_regs_t)            == 0x28U);
}

static void test_reset(void)
{
    GPIOA->ODR = 0xFFFFFFFFU;
    sim_gpio_reset();
    CHECK(GPIOA->ODR == 0U);
    CHECK(GPIOB->MODER == 0U);
}

static void test_write_read(void)
{
    sim_gpio_reset();

    GPIOA->ODR = 0x20U;
    CHECK(GPIOA->ODR == 0x20U);
}

static void test_ports_are_independent(void)
{
    sim_gpio_reset();

    GPIOA->ODR = 0x01U;
    GPIOB->ODR = 0x80U;
    CHECK(GPIOA->ODR == 0x01U);
    CHECK(GPIOB->ODR == 0x80U);
}

static void test_bit_macros_on_registers(void)
{
    sim_gpio_reset();

    SET_BIT(GPIOA->ODR, 5);
    CHECK(GPIOA->ODR == 0x20U);

    SET_BIT(GPIOA->ODR, 0);
    CHECK(GPIOA->ODR == 0x21U);          /* bit 5 kept */

    CLEAR_BIT(GPIOA->ODR, 5);
    CHECK(GPIOA->ODR == 0x01U);          /* bit 0 kept */

    TOGGLE_BIT(GPIOA->ODR, 3);
    CHECK(GPIOA->ODR == 0x09U);

    CHECK(READ_BIT(GPIOA->ODR, 3) == 1U);
    CHECK(READ_BIT(GPIOA->ODR, 4) == 0U);
}

static void test_two_bit_field(void)
{
    /* MODER uses 2 bits per pin: pin 5 occupies bits 10 and 11. */
    sim_gpio_reset();

    GPIOA->MODER = 0xFFFFFFFFU;
    GPIOA->MODER &= ~(3U << (5 * 2));    /* clear pin 5's field */
    CHECK(GPIOA->MODER == 0xFFFFF3FFU);

    GPIOA->MODER |= (1U << (5 * 2));     /* set it to 01 = output */
    CHECK(GPIOA->MODER == 0xFFFFF7FFU);
}

static void test_afr_array(void)
{
    sim_gpio_reset();

    GPIOA->AFR[0] = 0x11111111U;
    GPIOA->AFR[1] = 0x22222222U;
    CHECK(GPIOA->AFR[0] == 0x11111111U);
    CHECK(GPIOA->AFR[1] == 0x22222222U);
}

int main(void)
{
    test_layout();
    test_reset();
    test_write_read();
    test_ports_are_independent();
    test_bit_macros_on_registers();
    test_two_bit_field();
    test_afr_array();

    printf("GPIO registers: all tests passed (%d checks)\n", checks);
    return 0;
}