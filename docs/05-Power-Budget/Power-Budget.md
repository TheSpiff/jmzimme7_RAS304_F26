---
title: Power Budget
---

## Overview
This Board needs to power the IR Emitter and Receiver, and while the majority of the components are relatively low in current draw, plotting the actual values ensures that the planned power source is adequate for the intended purpose.


![PowerBudget](PowerBudget.png){style width:"350" height:"300;"}


## Conclusions

From the prepared Power Budget, the single 5V voltage regulator fed from external power will be adequate to supply voltage and current for the board. The components' combined power draw is within the limits of the regulator, and the components run off the PIC require relatively little current.

## Resouces

The power budget as a PDF download is available [*here*](IRPRoximityPowerBudget.pdf), and a Microsoft Excel Sheet [*here*](IRPRoximityPowerBudget.xlsx).
