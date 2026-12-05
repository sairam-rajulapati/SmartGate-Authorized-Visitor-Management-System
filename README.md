# SmartGate
SmartGate is an LPC2148-based Authorized Visitor Management System that uses keypad-based ID verification, RTC timestamping, and password-protected administrator access to manage visitor entry, exit, occupancy, and visit duration with LCD and UART monitoring.

## Table of Contents
1. [Introduction](#1-introduction)
2. [Methodology](#2-methodology)  
   - [Directions Considered](#directions-considered)  
   - [Problem Statement](#problem-statement)
   - [System Design Approach](#system-design-approach)
   - [State Diagram](#state-diagram)  
   - [State Table](#state-table)
3. [RTL Code](#RTL-Code)
   - [RTL Schematic View](#RTL-Schematic-View)
4. [TESTBENCH](#TESTBENCH)    
5. [Output Waveforms](#Output-Waveforms)

 

# 1. Introduction
SmartGate is an embedded-based Authorized Visitor Management System developed using the LPC2148 ARM7 microcontroller. The system is designed to manage visitor entry and exit securely by verifying predefined Visitor IDs stored in Flash memory. It uses a 4×4 keypad for entering visitor IDs, GPIO switches for entry and exit operations, and an internal Real-Time Clock (RTC) to record accurate timestamps.

A 16×2 LCD displays visitor information, system status, and error messages, while UART0 provides transaction logs to a PC. Additionally, the system includes password-protected administrator access through an external interrupt (EINT1), allowing authorized administrators to modify RTC settings securely.

The main objective of SmartGate is to improve visitor monitoring, prevent unauthorized access, maintain visitor occupancy records, and provide reliable entry and exit tracking.

# 2. Methodology
The SmartGate Authorized Visitor Management System is implemented using the LPC2148 ARM7 microcontroller. The methodology involves the following steps:

##1. System Initialization
Initialize the LPC2148 microcontroller, 16×2 LCD, GPIO pins, 4×4 keypad, RTC, timers, EINT1 interrupt, and UART0 communication. Display the system-ready message on the LCD.

2. Visitor ID Input
The visitor enters a four-digit ID using the 4×4 keypad and presses the '#' key to confirm. The entered ID is compared with the predefined authorized visitor IDs stored in Flash memory.

3. Visitor ID Verification
The system checks whether the entered ID is valid or invalid. Unauthorized IDs are rejected, and an access-denied message is displayed on the LCD.
4. Entry Registration
After successful ID verification, the visitor presses the entry switch (SW1). The system records the current date and time using the RTC, updates the visitor status, and increments the total occupancy count. Duplicate entry attempts are rejected.
5. Exit Registration
When the visitor leaves, the same authorized ID is entered, followed by pressing the exit switch (SW2). The system records the exit timestamp, calculates the total visit duration, updates the visitor status, and decreases the occupancy count. Invalid exit attempts are rejected.
6. Administrator Authentication
The administrator presses the SW3 switch connected to the EINT1 interrupt. The system requests an administrator password through the keypad. The entered password is masked on the LCD and verified before allowing access to RTC configuration.
7. Password-Protected RTC Configuration
After successful authentication, the administrator can modify the date and time using the keypad. The system validates the entered values before updating the RTC. RTC modification is allowed only when no visitors are inside.
8. LCD and UART Monitoring
The 16×2 LCD displays visitor IDs, entry and exit status, occupancy count, date, time, and error messages. UART0 transmits timestamped transaction logs, administrator authentication events, and RTC updates to a PC.
9. System Testing and Validation
The complete system is tested for authorized and unauthorized IDs, duplicate entries, invalid exits, incorrect passwords, administrator lockout, RTC configuration, and accurate visit-duration calculation.

##Methodology Flowchart

<img width="2890" height="2572" alt="mermaid-diagram" src="https://github.com/user-attachments/assets/22606f5a-6c30-46a0-9247-547e0fedfc12" />


