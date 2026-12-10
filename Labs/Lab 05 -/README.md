# Lab 05 — FreeRTOS I/O Controller

The task was to make running FreeRTOS controller on a MicroBlaze with switches readings, segment display and event logging.

## Questions

**1. Why is `tick_rate` set to 1000?**  
A tick rate of 1000 Hz means that one FreeRTOS tick equals 1 ms, making display to use a 2 ms delay during multiplexing.

**2. Which task has the least free stack?**  
The display_task had the least free stack.

**3. What changes if `display_task` gets priority 1?**  
The display_task will have a lower priority than the input, logger, and shell tasks. This woulld probably make display delays.