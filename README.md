# MSP430 labs: GPIO, interrupts, ADC and low-power modes

Labs from CE 6302 Microprocessors and Embedded Systems at UT Dallas (Fall 2019), on the TI MSP-EXP430F5529 board, written in C in Code Composer Studio.

| Folder | Lab |
|---|---|
| `lab1-gpio-interrupts-lcd/` | A button-driven menu on the board's LCD, with one button polled and one interrupt-driven, to show the difference between the two. |
| `lab2-adc-low-power/` | The 12-bit ADC in polling and interrupt modes, results on the LCD, and an interrupt waking the processor from a low-power mode (confirmed on an oscilloscope). |
| `docs/` | Lab reports |

The LCD driver (`HAL_Dogs102x6.c/.h`) is TI's and comes with the MSP-EXP430F5529 user experience package; it is not included here.

More projects: [hazem-af-younis.github.io/projects](https://hazem-af-younis.github.io/projects/)
