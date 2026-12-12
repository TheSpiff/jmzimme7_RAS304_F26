---
title: Hardware V2.0
---


## Possible Future Improvements

![schematic](Project_Subsytem_Schematic_3.png){style width:"350" height:"300;"}
**Figure 1:** The Original Schematic.

## IR Emitter and Receiver

Moving the IR Emitter and Receiver either off the board or to locations that allow for the attachment of a divider between them would help eliminate the Receiver detecting the Emitter directly without a reflecting surface. Alternatively, using an integrated Emitter/Receiver component with built-in separation would also solve this issue. Such a solution was considered during the design process, though a suitable part was not initally found, leading to the current two-component system. Adding a resistor between the board and the IR Emitter LED would help limit the current sent to the LED. Though this is not currently an issue, it would be ideal for optimizing efficiency. 

## Added Headers For Coding And Debugging

Adding an empty header to ground adjacent to a an empty header to VOFF would allow a jumper cable to be connected between the two. This allows the USB debugger to be connected and used while the board is under external 9V power. As the board is currently designed, it is necessary to unplug the board to alter code on the Curiosity Nano.

## Other Changes

Fixing the size of the mounting holes for the Barrel Jack Adapter would allow a more solid mount while requiring less solder to fill the gap. The current design has the pin holes oversized.

The spacing of the mounting holes for capacitors is currently the same as for the resistors. While this is a functional design, a smaller footprint could have been used to make the assembly and soldering process easier, as well as reducing the overall space consumed by the component layout.