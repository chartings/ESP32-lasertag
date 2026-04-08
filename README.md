# DISCLAIMER:
ESPtag is currently a work in progress and the code is unfinished. We are working to put together a prototype in early May of 2026. This page will receive periodic updates as we work towards that and this is not in any way meant to be used in its current state.

# ESPtag Overview

ESPtag is an open source laser tag system, similar to the Multiple Integrated Laser Engagement System used for military training exercises, but utilizing an ESP32 and ESP32-C3 microcontroller. Each 'system' is comprised of two components: the vest and the transmitter. These are separated to allow for a wireless transmitter, as opposed to being tethered by a wire.

### Protocol
ESPtag utilizes a custom protocol to transmit a packet using an infared light. Inspiration has been taken from the MilesTag 2 Protocol, but adjusted for shorter packet size as it had plenty of features that are not needed for this project.

Each packet consists of two sections: the header and the data. The header is a short 2400µs pulse and the data is a one byte packet sending the team and player information in a [T-T-P-P-P-P-P-P] format.

The following diagram is the pulse lengths for each aspect of a transmission, from the MilesTag 2 Protocol.
![transmission](https://laserwar.com/UploadImages/Photos/data-protocol-photo-24.jpg)
^Figure 1.1^

## Installation

To install the softawre onto your microcontrollers, you must have PlatformIO for VScode installed on your computer. Once that is done, simply download the .zip file and open the main.cpp file for BOTH the transmitter and receiver and change the player and team IDs as desired. Finally, install each folder onto their respective board as indicated by the folder name.


## Example Hardware and Schematics
Come back soon! Schematics are currently being developed and a parts list and guide will be here when the initial prototype is completed.
