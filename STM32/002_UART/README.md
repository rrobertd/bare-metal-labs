# About this project:

USART communication properly works. I implementad function which more or less safely transmits data via USART2. It is not possible to watch the data transmission on osciloscope or logicanalyzer because by deafult it is not connected to the `PA2` and `PA3` pins. However I menage to confirm proper communication using `screen` in Linux terminal. In next project I hope to use other USART in order to be able to measure the communication.

# USART module prototype

I need to use USART2 because it is connected with ST-link. The goal here is to send data via USB to the PC. 

USART1 does not have this feature which makes it not suitable for this project.

### Status:

Currently the sketch of whole program is made. 
USART module is done and the core is being implemented.

What went wrong?

At firs I haven't configuret MODER registers properly also I forgot to call setup func in main so nothing was configured.

After making some corrects on how GPIO should work and configuring some additional registers I tried to build this project once more.

I spend two days looking for an error in my code while I was using `~` instead `!` in logical condition