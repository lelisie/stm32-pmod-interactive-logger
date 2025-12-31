# PMOD Interactive Logger & Controller

STM32F401RE project using PMOD modules: LED, Button, micro-SD, and BLE.

**Repository:** [stm32-pmod-interactive-logger](https://github.com/YOUR_USERNAME/stm32-pmod-interactive-logger)  
**Status:** 🚧 In Development

## Project Overview

Interactive embedded system combining button input, LED output patterns, data logging to SD card, and wireless communication via BLE.

## Hardware Setup

### PMOD Connections
Connect PMOD modules to the STM32F401RE Nucleo board. Update the pin definitions in the driver files based on actual connections:

- **PMOD Button**: Update pins in `Drivers/Src/pmod_button.c`
- **PMOD LED**: Update pins in `Drivers/Src/pmod_led.c`
- **PMOD micro-SD**: Connected via SPI1 (update in STM32CubeMX)
- **PMOD BLE**: Connected via USART2 (update in STM32CubeMX)

### Pin Configuration Notes

The code uses these pin assumptions (update these in STM32CubeMX to match your hardware):
- **Buttons**: PA0-PA3 (GPIO Input with Pull-up)
- **LEDs**: PB0-PB7 (GPIO Output)
- **SD Card**: SPI1 interface
- **BLE**: USART2 interface (9600 baud)

## Setup Instructions

### 1. STM32CubeMX Configuration

1. Open STM32CubeMX and create a new project for STM32F401RE
2. Configure system clock (HSE if available, or HSI)
3. Enable the following peripherals:
   - **GPIO**: Configure pins for buttons (Input, Pull-up) and LEDs (Output)
   - **SPI1**: For SD card (Mode: Master, appropriate baud rate)
   - **USART2**: For BLE module (9600 baud, 8N1)
   - **RTC**: For timestamp generation
4. Generate code with initialization enabled

### 2. Add Project Files

1. Copy the driver files from `Drivers/` to your project
2. Copy `Core/Src/main.c` and `Core/Inc/main.h` (merge with generated code)
3. Add driver source files to your project compilation

### 3. Update Pin Definitions

Update the pin definitions in:
- `Drivers/Src/pmod_button.c` - Button GPIO pins
- `Drivers/Src/pmod_led.c` - LED GPIO pins

Match these with your STM32CubeMX GPIO configuration.

### 4. SD Card Setup

For SD card functionality:
1. Enable FatFS middleware in STM32CubeMX
2. Configure SPI for SD card
3. Update `Drivers/Src/pmod_sd.c` to use FatFS API instead of placeholder code

### 5. Compile and Flash

1. Build the project in STM32CubeIDE
2. Flash to your Nucleo board
3. Power on and test!

## Usage

### Button Functions

- **Button 1**: Next LED pattern
- **Button 2**: Previous LED pattern  
- **Button 3**: Toggle logging on/off
- **Button 4**: Reset system / Reset to pattern 0

### LED Patterns

1. **OFF**: All LEDs off
2. **ALL ON**: All LEDs on
3. **BINARY COUNT**: Binary counter pattern (0-255)
4. **KNIGHT RIDER**: Moving light effect
5. **BLINK ALL**: All LEDs blink together

### BLE Commands (To be implemented)

- `STATUS` - Get system status
- `PATTERN:X` - Set LED pattern (X = 0-4)
- `LED:X:ON/OFF` - Control individual LED
- `LOG:ON/OFF` - Enable/disable logging

### Data Logging

Button presses and system events are logged to `log.txt` on the SD card with timestamps.

## Project Structure

```
├── Core/
│   ├── Src/
│   │   └── main.c              # Main application
│   └── Inc/
│       └── main.h              # Main header
├── Drivers/
│   ├── Src/
│   │   ├── pmod_button.c       # Button driver
│   │   ├── pmod_led.c          # LED driver
│   │   ├── pmod_sd.c           # SD card driver
│   │   └── pmod_ble.c          # BLE driver
│   └── Inc/
│       ├── pmod_button.h
│       ├── pmod_led.h
│       ├── pmod_sd.h
│       └── pmod_ble.h
└── README.md                    # Project documentation
```

## Next Steps

1. **Complete SD Card Implementation**: Integrate FatFS library for file operations
2. **BLE Command Parser**: Implement full command parsing in BLE driver
3. **Add More Patterns**: Create additional LED animation patterns
4. **Error Handling**: Improve error recovery and status reporting
5. **Configuration Menu**: Add menu system accessible via buttons or BLE

## Troubleshooting

- **LEDs not working**: Check pin definitions match your hardware
- **Buttons not responding**: Verify GPIO configuration and debounce timing
- **SD card errors**: Ensure FatFS is properly configured and card is formatted
- **BLE not working**: Check UART baud rate and connection

## Development Tips

- Test each module independently before integration (LEDs first, then buttons, etc.)
- Use a logic analyzer or oscilloscope to debug communication issues
- Refer to PMOD module datasheets for pin connections
- Check STM32CubeMX pinout viewer to avoid pin conflicts

## Version Control

This project uses Git for version control. The repository includes a `.gitignore` file configured for STM32CubeIDE projects, excluding build artifacts, IDE files, and temporary files.

## License

Free to use and modify.

