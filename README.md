# register-sim-c

![CI](https://github.com/mervesulltan/register-sim-c/actions/workflows/ci.yml/badge.svg)

A register-level GPIO driver in C11, written the way it would be on an STM32 microcontroller, but simulated on a PC so it can be unit tested without hardware.

The registers are modelled as a struct of volatile 32-bit words laid out exactly like the STM32 GPIO block. In simulation the "ports" are ordinary variables in RAM. On real hardware the same driver code works unchanged; only the base addresses differ.

## Features

- Bit manipulation macros (set, clear, toggle, read) that touch only the requested bit
- GPIO register map as a struct, with offsets verified at compile time using _Static_assert
- volatile-qualified registers, so the compiler cannot reorder or remove accesses
- Driver for pin mode (input/output), write, toggle and read
- Writes use the BSRR register, so setting or clearing a pin needs one write and no read-modify-write
- 2-bit MODER fields are cleared before being set, so old modes cannot leak into new ones
- Argument checking: NULL ports and pin numbers above 15 are rejected without touching any register
- Unit tests for every module, built with -Wall -Wextra -Wpedantic -std=c11
- GitHub Actions CI runs all tests on every push

## Example

    gpio_init_output(GPIOA, 5);   /* pin 5 becomes an output */
    gpio_write(GPIOA, 5, true);   /* set via BSRR */
    gpio_toggle(GPIOA, 5);        /* flip the level */

    bool level;
    gpio_read(GPIOB, 2, &level);  /* read the input register */

## Architecture

    gpio.c (driver)  ->  gpio_regs.h (register map)  ->  RAM variables (simulation)
                                                     ->  fixed addresses (hardware)

- include/bits.h : bit macros
- include/gpio_regs.h : register struct, offsets, port definitions
- include/gpio.h and src/gpio.c : the driver
- src/gpio_sim.c : simulated ports and a helper that mimics BSRR behaviour
- tests/ : unit tests

## Build and test

Requires gcc and make (on Windows with MSYS2: mingw32-make).

    make test    # build and run all unit tests
    make clean   # remove build output

The simulation is selected with the compiler flag -DGPIO_SIM. Editors that do not know this flag may show false errors on gpio_regs.h; the real build is unaffected.

## Moving to real hardware

1. Build without -DGPIO_SIM so GPIOA and GPIOB use the fixed addresses.
2. Check the base addresses against the reference manual of your chip (the values in gpio_regs.h are examples for STM32L476).
3. Enable the GPIO peripheral clock in the RCC before using a port. This is not part of this project yet.
4. Do not call sim_gpio_apply(); the hardware updates ODR itself when BSRR is written.

## Limitations and future work

- In simulation, BSRR does not update ODR by itself; tests call sim_gpio_apply() to mimic the hardware
- If the same bit is written in both halves of BSRR, real hardware lets set win; the simulation does not model this
- gpio_toggle() reads ODR and then writes BSRR, so an interrupt between the two steps could cause a lost toggle
- RCC clock enable, pull-up/pull-down, output speed and alternate functions are not implemented yet

## License

MIT