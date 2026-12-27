# SmartGate: Authorized Visitor Management System with Password-Protected RTC Configuration 

## Table of Contents
1. [Project Overview](#1.ProjectOverview)
2. [Objectives ](#2.Objectives )
3. [Hardware Requirements](#2.HardwareRequirements )
4. [System Architecture and Block Diagram ](#4.SystemArchitectureandBlockDiagram )
5. [Hardware Connections](#5.HardwareConnections)
6. [Step-by-Step Working](#6.Step-by-StepWorking)
7. [Keypad Operations ](#7.KeypadOperations) 
   - [LCD Display Requirements ](#LCDDisplayRequirements )
8. [Demonstration Settings](#8.DemonstrationSettings)
9. [Example UART0 Terminal Log](#9.ExampleUART0TerminalLog)
10. [Development Milestones](#10.DevelopmentMilestones)
    - [Software organization ](#Softwareorganization )
11. [Validation Tests ](#11.ValidationTests)
12. [Implementation Notes](#12.ImplementationNotes)
13. [Expected Outcome ](#13.ExpectedOutcome)
14. [Student Deliverables](#14.studentDeliverables)
15. [Advantages](#15.Advantages)
16. [Disadvantages and Limitations](#16.DisadvantagesandLimitations)
17. [Project-Demonstration](#demonstration)



## 1.Project Overview

- SmartGate is an LPC2148-based visitor management system that accepts only predefined Visitor IDs stored in Flash program memory. A 4×4 keypad accepts IDs; two GPIO switches register entry and exit. The internal RTC timestamps transactions. A dedicated EINT1 switch requests password-protected RTC configuration. A 16×2 LCD is the primary local interface; UART0 provides detailed logs to a PC. 

- SmartGate is an LPC2148 ARM7-based Authorized Visitor Management System developed using Embedded C. The system manages visitor entry and exit by validating predefined Visitor IDs stored in Flash memory.

- It uses a 4×4 keypad for visitor identification, GPIO switches for entry and exit registration, and an internal Real-Time Clock (RTC) to record timestamps. A 16×2 LCD displays visitor information and system status, while UART0 transmits transaction logs to a PC.

- The system also provides password-protected administrator access through an external interrupt (EINT1), allowing authorized administrators to configure RTC date and time.


## 2. Objectives
- Validate Visitor IDs against a predefined Flash database. 
- Register authorized entry and exit and maintain occupancy and visit duration. 
- Use EINT1 to request password-protected RTC editing through LCD and keypad. 
- Reject unauthorized IDs, duplicate entries and invalid exits. 
- Record administrator authentication and RTC changes. 
- Display status and errors on LCD and transmit timestamped logs through UART0. 


## 3.	Hardware Requirements 

<img width="745" height="292" alt="image" src="https://github.com/user-attachments/assets/363a2968-2d0c-4084-a137-1a31d44228c2" />

## 4.	System Architecture and Block Diagram 
<img width="915" height="614" alt="image" src="https://github.com/user-attachments/assets/12a5c278-1888-4426-b041-7d0080b64549" />
Figure 1. SmartGate system architecture with Flash-based IDs and administrator configuration interrupt. 

The keypad accepts IDs and administrator credentials. SW1 and SW2 register entry and exit; EINT1 requests administrator authentication. The RTC supplies timestamps, RAM maintains visitor status, and UART0 reports events to the PC. 

## 5.	Hardware Connections 
<img width="728" height="253" alt="image" src="https://github.com/user-attachments/assets/a6e79570-3c03-4fc3-b1de-f1964291cdd6" />
<img width="726" height="102" alt="image" src="https://github.com/user-attachments/assets/e6c0938c-ae8c-4d76-aa1f-266b52dedca2" />
Use P0.3/EINT1 if accessible and free on the trainer board. Preserve standard LCD and UART0 wiring. Use active-low switches with suitable pull-ups and compatible logic levels. 

## 6.	Step-by-Step Working 
- Initialization: Initialize LCD first for debugging, then GPIO, keypad, RTC, timers, EINT1/VIC and UART0. Initialize visitor status and display system readiness.
- Visitor identification: Enter a four-digit ID and press #. Search the predefined Flash database; reject unknown IDs and display the result. Clear the selected ID after each transaction.
- Entry: Press SW1 after ID validation. Reject duplicate entry; otherwise record the RTC timestamp, mark the visitor inside and increment occupancy. 
- Exit: Press SW2 after ID validation. Reject an ID not currently inside; otherwise record the exit timestamp, calculate duration and decrement occupancy. 
- Configuration request: Press SW3 (EINT1). The ISR sets a volatile request flag and acknowledges the interrupt. The main loop cancels pending visitor input and opens the administrator password prompt. 
- Authentication: Enter the predefined password using the keypad; mask digits on LCD. Reject incorrect passwords; after three failures lock administrator access for 30 seconds. Do not log passwords. 
- RTC editing: After authentication, edit date and time using the keypad. Validate before committing; allow changes only when occupancy is zero. # confirms, * cancels, D exits. 
- Close the session after update, cancellation or 60 seconds of inactivity. 
- Logging: Transmit timestamped entry, exit, unauthorized ID, authentication and RTC update events via UART0. Log both old and new RTC values. 

## 7.	Keypad Operations 

<img width="737" height="200" alt="image" src="https://github.com/user-attachments/assets/5cf87f91-d61c-47f7-b350-f69d7a0edc69" />

## LCD Display Requirements 
Normal: TIME:10:30:00 / VISITORS IN: 00 
 
ID input: ENTER VISITOR ID / 1001 #=OK 
 
Entry: ID:1001 ENTRY OK / VISITORS IN: 01 
 
Admin: ENTER PASSWORD / **** #=OK 
 
RTC: SET TIME HHMMSS / 103000 #=OK 
 
Error: INVALID ID / ACCESS DENIED  
Each slash separates LCD rows (maximum 16 characters). Validate calendar dates, leap years and time ranges. Reject invalid input without changing RTC values. 

## 8.	Demonstration Settings 
<img width="732" height="187" alt="image" src="https://github.com/user-attachments/assets/a377e48f-2783-4f29-8035-150b8295f207" />
Store authorized IDs and the demonstration password as read-only constants in Flash. Maintain visitor status and timestamps in RAM. The credential is for laboratory demonstration only. 

## 9.	Example UART0 Terminal Log 
SMARTGATE READY | 24/11/2026 09:00:00 
 
09:15:20 ID=1001 ENTRY | INSIDE=01 
 
09:20:15 ID=2001 UNAUTHORIZED 
 
10:30:30 ID=1001 EXIT | DURATION=01:15:10 | INSIDE=00 
 
10:40:00 EINT1 ADMIN REQUEST 
 
10:40:05 AUTHENTICATION SUCCESS 
 
RTC OLD: 24/11/2026 10:40:30 
 
RTC NEW: 24/11/2026 10:45:00 
 
ADMIN SESSION CLOSED 

Development approach: Complete and verify the LCD driver first. Reuse it to display intermediate values, input states and errors at every subsequent milestone. Complete each milestone and demonstrate its expected result before proceeding. 

## 10.	Development Milestones 
<img width="730" height="462" alt="image" src="https://github.com/user-attachments/assets/f8b56f97-3459-4866-91b7-7da1fcbcc431" />

## Software organization 
- Maintain separate reusable driver files: lcd.c/h, gpio.c/h, keypad.c/h, rtc.c/h, timer.c/h, interrupt.c/h and uart.c/h. Use database.c/h for authorized IDs, visitor.c/h for transaction logic, menu.c/h for administrator authentication and RTC editing, main.c for integration and Startup.s for ARM7 startup. Use register-level Embedded C in Keil µVision. 
- Milestone acceptance: Demonstrate each module on hardware, record LCD output and test results, and retain the tested source files. Do not proceed until the current milestone passes. 

## 11.	Validation Tests 

<img width="732" height="467" alt="image" src="https://github.com/user-attachments/assets/13651581-f0da-468e-bf73-664115afb78b" />

## 12.	Implementation Notes 
- Use CCLK 60 MHz and PCLK 15 MHz; UART0 at 9600 baud, 8N1.
- Configure EINT1 for falling edges, debounce switches, clear EXTINT by writing bit 1 and acknowledge VIC.
-  Keep ISR short; perform LCD, keypad, RTC and UART work in the main loop. Use a timer for lockout and session timeout. RTC edits are restricted to zero occupancy to preserve duration calculations.
-   RAM records are lost on reset; capture serial logs on the PC. 

## 13.	Expected Outcome 
Students demonstrate a working ARM7 visitor management system integrating LCD, GPIO, keypad, Flash-based ID validation, RTC, timers, EINT1/VIC, password-protected configuration and timestamped UART reporting. 

## 14.	Student Deliverables 

Submit the complete Keil project and modular source files, hardware diagram, milestone-wise test records, LCD photographs, UART logs and final demonstration of authorized entry/exit and administrator RTC configuration. 

## 15.	Advantages 
-  Rejects unregistered Visitor IDs.
- 	Prevents duplicate entry and invalid exit registrations.
- 	provides standalone monitoring through LCD and keypad.
- 	restricts RTC editing to authenticated administrators.
-  Maintains occupancy and visit duration. 
- 	Provides timestamped serial logs for auditing. 
-  supports modular development and LCD-based debugging. 

## 16.	Disadvantages and Limitations 
- 	Fixed IDs require firmware modification to add or remove users.
- 	 Fixed administrator password requires reprogramming.
- 	 RAM-based visitor records are lost on reset.
- 	 Historical logs require PC-side capture.
-   Knowing an authorized ID does not verify personal identity.
-   No remote administration in the basic version.
- 	Hardcoded credentials are unsuitable for production security. 

## The SmartGate Authorized Visitor Management System is implemented using the LPC2148 ARM7 microcontroller. The methodology involves the following steps:

 1. System Initialization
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

## Methodology Flowchart

<img width="2890" height="2572" alt="mermaid-diagram" src="https://github.com/user-attachments/assets/22606f5a-6c30-46a0-9247-547e0fedfc12" />

## 17. Project-Demonstration
## step1: 
- The interface shows like time and day  in the 1st line of LCD , on the 2nd line displays SW1 for IN  and  SW2 for OUT

<img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/ef61a8ed-ad08-4905-ba57-85ac15810852" />

## step2: 
- Its asking for Enter visitor ID - we enter the ID is 441

<img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/127b45cf-a1e1-41c8-bae4-b254dcdebca8" />

## step3: 
- if you enter invalid id it will dispaly the message INVALID ID - ACCESS DENIED
- INVALID ID

  <img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/60344770-320c-448e-9274-ae0165678126" />

- ACCESS DENIED

<img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/0054aec3-80c6-4b15-b80c-f07a640dd287" />

## step4:
- for exiting an ID we have an option exit id - for that SW2 (switch) is pressed,then it asking for enter exit id . now we are exiting that previously entered id i.e 441

<img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/2eabd20e-6bb4-4176-bf4c-00b0ed83aa3b" />

## step5:
- after exiting that id in the lcd it display's like exit success and duration of the ID also 

<img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/cc215633-8a03-4aa7-9a07-d41f65584f53" />

