Operating Systems Worksheet 1 — An Echo of Assembler

Introduction

This README contains my work for Worksheet 1 of the Operating Systems module.

The purpose of this worksheet was to develop my understanding of Assembly programming, calling C functions from Assembly, using loops and conditionals, working with arrays and automating program builds using Makefiles.


Task 1-Assembelly Planning

Adding the Two Intergers.

Purpose of this Task:

The Main purpose of this is to perform a basic addition operation in assembly language. It takes two integers stored in memory, adds them together and displays the answer using the supplied print_int function.

What Actualy Happens:
m
the Program has two values that are stored in the data section. These 2 numbers are 10 and 20 The first number is put into the EAX register.  EAX holds the value during the calculation. The add instruction adds the second number to the value already stored in EAX. This is used to hold the result of the calculation. The istructions after it allow there to be a second number

Once the calculation is complete, print_int will show the number and print_nl will show  the output on a new line. Lastly  the program will return  a value of zero to show  that the process  has finished.

Example code used:
mov eax, [num1]

add eax, [num2]

call print_int

call print_nl

Code Results: ./task1:

I ran the program using ./task1. The output was 30, which is the correct result of adding 10 and 20.

<img width="640" height="56" alt="Screenshot 2026-10-26 at 14 08 19" src="https://github.com/user-attachments/assets/2145e63c-adbd-4548-bc1f-d81b60f0dd23" />



Program 2: Subtracting Two Integers

Purpose of this task

What we did in  this program is that we had to  perform subtraction using assembly language. what it does is that it  subtracts one integer from another and displays the result.

What actually happens

The program stores the numbers  30 and 10 in the data section. The mov instruction loads the first number into the EAX register. The sub instruction subtracts the second number from the value in EAX.

The print_int function displays the result, while print_nl moves the output to a new line. The program then returns zero to indicate that it has finished the process.


Example of the Code:

```asm
mov eax, [num1]
sub eax, [num2]
call print_int
call print_nl
```
Result of this code:

Test result

I ran the program using ./task1_2. The output was 20, which is the correct result of subtracting 10 from 30.

<img width="661" height="54" alt="Screenshot 2026-10-29 at 14 37 11" src="https://github.com/user-attachments/assets/afb83c15-17ff-46fa-8c91-3cb6b1baaef6" />


Task 2 — Loops and Conditionals

Program 1: Repeating a Welcome Message

Purpose

The purpose of this program is to use loops and conditional statements in Assembly language. It asks the user for their name and how many times they want a welcome message to appear.

How the program works

The program asks the user to enter a number and checks whether it is greater than 50 and less than 100.

If the number is within the allowed range, the program asks for the user's name and displays a welcome message the requested number of times.

If the number is too small or too large, the program displays an error message.

This program helped me understand how loops and conditional jumps can be used to control the execution of an Assembly program.

Example code

cmp eax, 50
jle error_message

cmp eax, 100
jge error_message

Results

The program was tested with valid and invalid repetition counts to check that the conditions worked correctly.


Photo:

Program 3: Adding Numbers Within a Range

Purpose

The purpose of this program is to extend the previous array and summation exercise by allowing the user to enter their own starting and ending numbers.

How the program works

The program asks the user to enter the first and last numbers of a range.

It checks whether the range is valid. If the starting number is greater than the ending number, an error message is displayed.

If the range is valid, the program uses a loop to add all the integers between the two numbers, including the starting and ending values.

Results

I tested the program using the range 50 to 70.

The program correctly calculated the total as 1260.

I also tested an invalid range, from 70 to 30, and the program correctly displayed an error message.


## Task 3 — Makefile

For this task, I created a Makefile in the root directory of my repository to automate the assembling and linking of the programs.

The Makefile contains rules for building all five programs from Tasks 1 and 2. I also created a default `all` target, which allows all five programs to be built by running a single command.

- `make` builds all five programs.
- `make clean` removes generated object files, executables and the build directory.

I tested the Makefile by running `make clean`, followed by `make`. All five programs compiled and linked successfully.

I also tested `Task2_3` using the range 50 to 70. The program correctly calculated the total as 1260.



Repository Structure

My repository is organised into separate folders to keep the Assembly source files organised by task.

Worksheet-1/
│
├── README.md
├── Makefile
│
└── src/
    ├── ASM/
    │   ├── asm_io.asm
    │   └── asm_io.inc
    │
    ├── Task1/
    │   ├── task1.asm
    │   └── task1_2.asm
    │
    ├── Task2/
    │   ├── task2.asm
    │   ├── task2_2.asm
    │   └── Task2_3.asm
    │
    └── driver.c

Conclusion:

Completing this worksheet has helped me develop a better understanding of low-level programming using Assembly language.

I have gained experience working with registers, memory, arithmetic operations, loops, conditional statements and arrays.

I have also learned how to call C functions from Assembly and how to use Makefiles to automate the process of building multiple programs.