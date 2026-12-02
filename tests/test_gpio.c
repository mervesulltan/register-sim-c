#include <stdio.h>
#include <stdlib.h>
#include "gpio.h"

static int checks = 0;

#define CHECK(cond)                                                  \
    do {                                                             \
        checks++;                                                    \
        if (!(cond)) {                                               \
            printf("FAIL: %s (line %d)\n", #cond, __LINE__);         \
            exit(1);                                                 \
        }                                                            \
    } while (0)

static void test_init_output(void)
{
    sim_gpio_reset();

    CHECK(gpio_init_output(GPIOA, 5) == GPIO_OK);
    CHECK(GPIOA->MODER == 0x00000400U);          /* pin 5 = 01 */

    CHECK(gpio_init_output(GPIOA, 0) == GPIO_OK);
    CHECK(GPIOA->MODER == 0x00000401U);          /* pin 0 added, pin 5 kept */
}

static void test_init_clears_old_mode(void)
{
    sim_gpio_reset();

    GPIOA->MODER = 0xFFFFFFFFU;                  /* every pin analog (11) */
    CHECK(gpio_init_output(GPIOA, 5) == GPIO_OK);
    CHECK(GPIOA->MODER == 0xFFFFF7FFU);          /* pin 5 became 01 */

    CHECK(gpio_init_input(GPIOA, 5) == GPIO_OK);
    CHECK(GPIOA->MODER == 0xFFFFF3FFU);          /* pin 5 became 00 */
}

static void test_write(void)
{
    sim_gpio_reset();

    CHECK(gpio_write(GPIOA, 5, true) == GPIO_OK);
    sim_gpio_apply(GPIOA);
    CHECK(GPIOA->ODR == 0x20U);

    CHECK(gpio_write(GPIOA, 0, true) == GPIO_OK);
    sim_gpio_apply(GPIOA);
    CHECK(GPIOA->ODR == 0x21U);                  /* pin 5 kept */

    CHECK(gpio_write(GPIOA, 5, false) == GPIO_OK);
    sim_gpio_apply(GPIOA);
    CHECK(GPIOA->ODR == 0x01U);                  /* pin 0 kept */
}

static void test_toggle(void)
{
    sim_gpio_reset();

    CHECK(gpio_toggle(GPIOA, 3) == GPIO_OK);
    sim_gpio_apply(GPIOA);
    CHECK(GPIOA->ODR == 0x08U);

    CHECK(gpio_toggle(GPIOA, 3) == GPIO_OK);
    sim_gpio_apply(GPIOA);
    CHECK(GPIOA->ODR == 0x00U);
}

static void test_read(void)
{
    bool level = false;

    sim_gpio_reset();

    GPIOA->IDR = 0x04U;                          /* simulate pin 2 driven high */
    CHECK(gpio_read(GPIOA, 2, &level) == GPIO_OK);
    CHECK(level == true);
    CHECK(gpio_read(GPIOA, 3, &level) == GPIO_OK);
    CHECK(level == false);
}

static void test_ports_independent(void)
{
    sim_gpio_reset();

    gpio_write(GPIOA, 1, true);
    sim_gpio_apply(GPIOA);
    CHECK(GPIOA->ODR == 0x02U);
    CHECK(GPIOB->ODR == 0x00U);
}

static void test_errors(void)
{
    bool level = false;

    sim_gpio_reset();

    CHECK(gpio_init_output(NULL, 1)  == GPIO_ERR_NULL);
    CHECK(gpio_init_output(GPIOA, 16) == GPIO_ERR_PIN);
    CHECK(gpio_write(GPIOA, 99, true) == GPIO_ERR_PIN);
    CHECK(gpio_toggle(NULL, 0)        == GPIO_ERR_NULL);
    CHECK(gpio_read(GPIOA, 0, NULL)   == GPIO_ERR_NULL);
    CHECK(gpio_read(GPIOA, 16, &level) == GPIO_ERR_PIN);

    CHECK(GPIOA->MODER == 0U);                   /* bad calls changed nothing */
    CHECK(GPIOA->BSRR == 0U);
}

int main(void)
{
    test_init_output();
    test_init_clears_old_mode();
    test_write();
    test_toggle();
    test_read();
    test_ports_independent();
    test_errors();

    printf("GPIO driver: all tests passed (%d checks)\n", checks);
    return 0;
}