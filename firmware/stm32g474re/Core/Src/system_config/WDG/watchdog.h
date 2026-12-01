#include "stm32g474xx.h"
#include "core_cm4.h"
#include "GPIO/gpio.h"

#define KEY1 0x45670123
#define KEY2 0xCDEF89AB
#define OPTKEY1 0x08192A3B
#define OPTKEY2 0x4C5D6E7F
#define IWDG_KICK 0x0000AAAA
#define IWDG_START 0x0000CCCC
#define IWDG_ENABLE 0x00005555
#define APB1_FREQ 170000 //KHz
#define WATCHDOG_TIMER TIM3
#define LSI_FREQ 32 //KHz
#define IWDG_MAX_TIMEOUT 32768 //ms

/**
 * Initializes and Configures the iwdg
 * Also initiates timer hardware interrupt for kicking iwdg
 * @param ms timeout in ms between 10ms and 32768 (MAX) seconds
 *
 */
void watchdog_init(int ms);

/**
 * Initializes and configures the iwdg
 *
 * @param ms timeout in ms between 10ms and 32768 (MAX) seconds
 */
void watchdog_iwdg_config(int ms);

/**
 * Configures the hardware interrupt for WATCHDOG_TIMER
 * @param ms the time in ms in between interrupts
 */
void watchdog_interrupt_config(int ms);

/**
 * Configures what to do when the interrupt is called
 */
void TIM3_IRQHandler();
