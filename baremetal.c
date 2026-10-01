#include "stm32f4xx.h"

#define OLED_ADDR 0x78  // SSD1306 I2C address (shifted for write)

void I2C1_Init(void) {
    // Enable clocks
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;

    // Configure PB6, PB7 as AF4 (I2C1)
    GPIOB->MODER &= ~((3 << (6*2)) | (3 << (7*2)));
    GPIOB->MODER |= (2 << (6*2)) | (2 << (7*2)); // AF mode
    GPIOB->OTYPER |= (1 << 6) | (1 << 7);        // Open-drain
    GPIOB->AFR[0] |= (4 << (6*4)) | (4 << (7*4));// AF4

    // Reset I2C1
    I2C1->CR1 |= I2C_CR1_SWRST;
    I2C1->CR1 &= ~I2C_CR1_SWRST;

    // Configure clock (assuming 16 MHz APB1)
    I2C1->CR2 = 16;          // 16 MHz
    I2C1->CCR = 80;          // 100kHz standard mode
    I2C1->TRISE = 17;        // Rise time

    I2C1->CR1 |= I2C_CR1_PE; // Enable I2C
}

void I2C1_Start(void) {
    I2C1->CR1 |= I2C_CR1_START;
    while (!(I2C1->SR1 & I2C_SR1_SB));
}

void I2C1_Stop(void) {
    I2C1->CR1 |= I2C_CR1_STOP;
}

void I2C1_Write(uint8_t data) {
    I2C1->DR = data;
    while (!(I2C1->SR1 & I2C_SR1_TXE));
}

void OLED_WriteCommand(uint8_t cmd) {
    I2C1_Start();
    I2C1_Write(OLED_ADDR);   // Address + Write
    I2C1_Write(0x00);        // Control byte: command
    I2C1_Write(cmd);
    I2C1_Stop();
}

void OLED_Init(void) {
    OLED_WriteCommand(0xAE); // Display OFF
    OLED_WriteCommand(0xA6); // Normal display
    OLED_WriteCommand(0xAF); // Display ON
}
