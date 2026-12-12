---
title: Individal Block Diagram
---

## Overview

This Block Diagram serves as an intial visualization of the final requirements of the circuit. The circuit runs on one main 5V Voltage Regulator, which the major components tie into when needed. The IR Emitter runs off the board's integrated PWM, and the IR Receiver feeds into a GPIO Input Port Through an Op-Amp. The board connects to the main control hub through an eight-wire ribbon cable, feeding UART Output and accepting UART Input and an E-Stop signal through a GPIO.

The IR Emitter and Receiver systems function as a proximity sensor to detect objects in the claw and detect when they are no longer present. The UART and E-Stop facilitate communication and coordination with the other boards.

## Block Diagram 


![Individual Block diagram ](Joseph_Zimmerman_Board_Review.png)
