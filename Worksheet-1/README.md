Task 1-Assembelly Planning

Adding the Two Intergers.

Purpose of this Task:
The Main purpose of this is to perform a basic addition operation in assembly language. It takes two integers stored in memory, adds them together and displays the answer using the supplied print_int function.

What Actualy Happens:
the Program has two values that are stored in the data section. These 2 numbers are 10 and 20 The first number is put into the EAX register.  This is used to hold the result of the calculation. The istructions after it allow there to be a second number

Once the calculation is complete, print_int will show the number and print_nl will show  the output on a new line. Lastly  the program will return  a value of zero to show  that the process  has finished.

Example code used:
mov eax, [num1]

add eax, [num2]

call print_int

call print_nl

Code Results: ./task1:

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


## Task 3 — Makefile

For this task, I created a Makefile in the root directory of my repository to automate the assembling and linking of the programs.

The Makefile contains rules for building all five programs from Tasks 1 and 2. I also created a default `all` target, which allows all five programs to be built by running a single command.

- `make` builds all five programs.
- `make clean` removes generated object files, executables and the build directory.

I tested the Makefile by running `make clean`, followed by `make`. All five programs compiled and linked successfully.

I also tested `Task2_3` using the range 50 to 70. The program correctly calculated the total as 1260.
