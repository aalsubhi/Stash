/*****************************************************************
 Author: Simeon Babatunde and Arwa Alsubhi
 Date: January 7, 2019
 Purpose:
 This library was written to enable easy debugging of Embedded C
 programs on TI MSP430Fr5994. It allows you to print string, number,
 or content of variables on a screen/terminal using printStr("foo") or
 printNum(500) statements.
 Setup:
 1. Copy both serialmonitor.h and serialmonitor.c into your project dir. and
    include serialmonitor.h in your main.c. Then call the configureClockAndUART();
    function in the main setup.
 2. Update your makefile with the serialmonitor information or use the sample
    makefile here.
 3. On your teminal, install the screen module using : sudo apt install screen
 4. Connect your MSP430 to your laptop and check the port using: ls /dev/
    many open ports will show up but look out for ttyACM1 (Linux user) or
    cu.usbmodemxxxx (Mac user), where xxxx is a number, choose the second port.
 5. Establish a connection using : screen /dev/ttyACM1 9600 or
    screen /dev/cu.usbmodemxxxx 9600

 Hurray! you can now print values in your program and see them on the terminal,
 just like would in Energia.
*****************************************************************/
