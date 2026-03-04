# LIGHT_INTENSITY_BASED_MOTOR_SPEED_CONTROL
GOAL: Build a closed-loop system that varies motor speed with light intensity. 
Bright light → Faster motor Low light → Slower / stop

Milestone 1: Measure ambient light intendity using the LDR -> ADC
-> Interface the LDR with pin P1.2 of the PSoc board. Configure the ADC to measure the voltage across the LDR with a resolution of 12 bits and set it to operate in continuous mode.
-> Continously monitor the ADC voltage in a loop of the main subroutine

Milestone 2: Implement a 100Hz timer functionality that adjusts motor speed based on the light intensity.
-> Set up a timer module with an interrupt feature to gernerate a terminal count (TC) interrupt at a frequency of 100Hz by appropriately configuring the timer colck
-> Setup a second timer module to gernerate a 1KHz PWM signal output on pin P1.2
-> Implement a timer interrupt handler function for the 100Hz timer, this ISR monitors the light intensity and adjusts the PWM duty cycle set it 25% if the ADC reading exceeds 1500 and set it to 75% if the ADC reading goes below 1400.
(if neccessary, adjust the potentiometer in the LDR board)

 Milestone 3: Implement an average of last 10 samples for LDR ADC and decide the PWM duty cycles based on average value.
 -> Ensure that the ADC reading retrieved by the 100Hz timer is the average of last 10 readings
 -> In the 100Hz timer interrupt handler, use this the average to update the duty of the PWM.
 
