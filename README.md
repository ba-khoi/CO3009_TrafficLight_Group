\# CO3009 Traffic Light System

\## Target

STM32F103RB / XNUCLEO-F103RB



\## IDE

STM32CubeIDE 1.7.0



\## Clock

\- SYSCLK: 64 MHz

\- TIM2 clock: 64 MHz

\- Prescaler: 6399

\- Counter period: 99

\- Tick: 10 ms



\## Build

Import as an existing STM32CubeIDE project and build.



\## Team workflow

\- main: stable project

\- dev: integration

\- feature/scheduler: scheduler

\- feature/peripherals: peripheral modules

\- feature/fsm: finite state machines



\## Team responsibilities

* Khôi: Board configuration, scheduler, software timer.
* Khánh: Buttons, traffic lights, LCD, DHT20.
* Mạnh: Automatic, manual and tuning FSMs.

