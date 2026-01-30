fail-safe controller that manages system states based on user input and
sensor thresholds.

->the system starts in idle state where peripherals are in low power inactive mode and yellow led is in on state

-> when the button is pressed for more than 400 milliseconds, the system wakes up into an active state and the blue led is turned on and yellow is turned off. the system then starts to monitor the temperature every second.

-> when the temperature is higher than threshold for more than 3 seconds continuously then the system enters the ALARM state, the buzzer turns on and red led is turned on and other leds are turned off.

-> during the alarm state when the button is pressed thrice within 1.5 seconds the system turns back into idle state.
-> In idle state when the button is long pressed for 2 seconds, the system goes back into idle state.