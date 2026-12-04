# Worksheet 2 Part 1 – Starting a Tiny OS

## 1. Project Overview

This project involves developing a small operating system (Tiny OS) from scratch, following The Little Book of OS Development.

The project explores the boot process, assembly programming, communication between assembly and C, and the development of a framebuffer driver.

The worksheet has three tasks:

- **Task 1:** Creating a bootable kernel using a Multiboot header, GRUB and QEMU.
- **Task 2:** Transferring control from assembly to C and implementing C functions.
- **Task 3:** Developing a framebuffer driver to display text.

## 2. Project Structure

```text
Worksheet-2/
├── drivers/
├── source/
│   ├── loader.asm
│   ├── link.ld
│   └── kmain.c
├── iso/
│   └── boot/
│       ├── kernel.elf
│       └── grub/
│           ├── menu.lst
│           └── stage2_eltorito
├── Makefile
├── README.md
└── .gitignore
```

## 3. Task 1 – Bootloader

### 3.1 Objective

I Created a basic bootable kernel that can be loaded by GRUB and execute an assembly instruction that places the value `0xCAFEBABE` into the EAX register.

### 3.2 Implementation

The bootloader was written in NASM assembly in `source/loader.asm`.

A Multiboot header was included so that GRUB could recognise the kernel as a valid Multiboot executable.

The header contains three values:

- `MAGIC_NUMBER`: Identifies the Multiboot header.
- `FLAGS`: Specifies the required Multiboot flags.
- `CHECKSUM`: Helps validate the header.

These where the Instructions that i Used:

```asm
mov eax, 0xCAFEBABE
```

This places the hexadecimal value `0xCAFEBABE` into the EAX register.

An infinite loop was then used to prevent the processor from continuing into unintended memory.

### 3.3 Linker Script

The file `source/link.ld` controls how the kernel is arranged in memory.

The kernel entry point is specified using:

```ld
ENTRY(loader)
```

The kernel is loaded at:

```ld
. = 0x00100000;
```

This sets the starting memory address to 1 MB.

The linker script also organises the kernel sections, including `.text`, `.rodata`, `.data` and `.bss`.

### 3.4 GRUB Configuration

The file `iso/boot/grub/menu.lst` configures GRUB to load the kernel:

```text
default=0
timeout=0
title os
kernel /boot/kernel.elf
```

The GRUB Legacy stage 2 bootloader file was also placed inside `iso/boot/grub/`.

### 3.5 Creating and Testing the ISO

The ISO image was created using `genisoimage`.

The kernel was tested using QEMU:

```bash
qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt
```

CPU register information was written to `logQ.txt`.

The following command was used to inspect the EAX register:

```bash
grep -i "eax=" logQ.txt | tail
```

The output showed:

```text
EAX=cafebabe
```

This confirmed that the kernel successfully executed the assembly instruction.

### 3.6 Screenshot Evidence

**Figure 1 – GRUB recognising and loading the kernel**

<img width="1410" height="47" alt="task1_grub_multiboot" src="https://github.com/user-attachments/assets/4c3ebe2a-1e82-47da-8205-bf656cbcecae" />

**Figure 2 – CPU register showing EAX = CAFEBABE**

<img width="834" height="175" alt="Screenshot 2026-12-04 at 16 40 29" src="https://github.com/user-attachments/assets/00be6382-408e-49e8-891d-4ed3857fa31c" />

---

## 4. Task 2 – Calling C from Assembly

### 4.1 Objective

Extend the kernel to allow assembly code to transfer control to C code and implement the required C functions.

### 4.2 Assembly Stack Setup

The assembly bootloader was extended in `source/loader.asm`.

A 4 KB stack was reserved:

```asm
KERNEL_STACK_SIZE equ 4096
```

The stack pointer was initialised before calling the C entry function:

```asm
mov esp, kernel_stack + KERNEL_STACK_SIZE
call kmain
```

The `extern kmain` declaration tells NASM that the `kmain` function is defined elsewhere.

The `call` instruction transfers execution to the C function.

### 4.3 C Functions

The file `source/kmain.c` contains the C implementation.

Three functions have been created:

**1. sum_of_three**

Adds three integer arguments and returns their sum.

```c
int sum_of_three(int arg1, int arg2, int arg3)
{
    return arg1 + arg2 + arg3;
}
```

**2. multiply_two**

Multiplies two integer arguments.

```c
int multiply_two(int num1, int num2)
{
    return num1 * num2;
}
```

**3. larger_of_two**

Compares two integers and returns the larger value.

```c
int larger_of_two(int num1, int num2)
{
    if (num1 > num2)
    {
        return num1;
    }

    return num2;
}
```

### 4.4 Testing Variables

Three global volatile variables have been declared to store the results:

```c
volatile int sum_result;
volatile int multiply_result;
volatile int larger_result;
```

The `kmain` function calls each function and stores its result.

The expected results for the current test inputs are:

| Function | Inputs | Expected result |
|---|---|---:|
| `sum_of_three` | 1, 2, 3 | 6 |
| `multiply_two` | 4, 5 | 20 |
| `larger_of_two` | 7, 9 | 9 |

**Testing status:** 
He kernel was successfully built and executed in QEMU. GDB was used to verify that the three functions produced the expected results: 6, 20 and 9.

### 4.5 Screenshot Evidence

**Figure 3 – Assembly stack setup and call to kmain**

<img width="529" height="671" alt="Task 2 Screenshot 1" src="https://github.com/user-attachments/assets/b134d2c8-cce4-4747-85b0-05823bd469ca" />


**Figure 4 – C functions implemented in kmain.c**

<img width="466" height="629" alt="Task 2 Screenshot 2" src="https://github.com/user-attachments/assets/4f528729-b195-4fc9-8ad1-36b69f63ff20" />


**Figure 5 – Successful compilation and testing of Task 2**


<img width="1062" height="206" alt="Task 2 Screenshot 3" src="https://github.com/user-attachments/assets/6cc3ca58-4393-4976-94d2-c50efd113db8" />


<img width="325" height="141" alt="Task 2 Screenshot 4" src="https://github.com/user-attachments/assets/e6ecd1ee-8d09-406d-80c4-775cd94f71fd" />


---

## 5. Task 3 – Framebuffer Driver

### 5.1 Objective

Develop a framebuffer driver that allows the operating system to display text.

### 5.2 Implementation

I created the framebuffer driver using C and assembly. All the driver files were placed inside the drivers folder.
The driver contains four files:

framebuffer.c – Contains the main code that controls what appears on the screen.

framebuffer.h – Contains the list of framebuffer functions.

io.asm – Contains assembly code used to send data to hardware ports.

io.h – Allows the C code to use the assembly function.

The driver uses memory address 0xB8000 to display text on the screen. The screen has 80 columns and 25 rows. Each character uses two bytes. One stores the character, and the other stores its text and background colours.

I used volatile when accessing the framebuffer memory. This tells the compiler that these memory values are being used directly by the hardware and should not be removed during optimisation.

I created the following functions:

fb_move(x, y) – Moves the cursor to a chosen position on the screen.

fb_write(str) – Displays text on the screen.

fb_write_dec(number) – Converts a number into decimal form and displays it.

fb_set_colour(fg, bg) – Changes the text and background colours.

fb_clear() – Clears the screen.

I also created an assembly function called outb(). This sends data to hardware ports. The framebuffer driver uses it to control the screen cursor through ports 0x3D4 and 0x3D5.

I updated the Makefile so that it compiles the new driver files and includes them when building the operating system.

### 5.3 Testing

 tested the operating system by rebuilding it and running it in QEMU using Curses display mode.

The operating system successfully displayed the results from the C functions created in Task 2:

Sum of three numbers: 6

Multiplication result: 20

Larger number: 9

I also tested the framebuffer functions and confirmed that:

Text appeared correctly on the screen.

Text colours could be changed.

The cursor could be moved to a chosen position.

The screen could be cleared.

I also tested the QEMU Telnet monitor by connecting through port 45490. I used the info registers command, which successfully displayed information about the virtual CPU registers.

The tests showed that the framebuffer driver was working correctly.

### 5.4 Screenshot Evidence

**Figure 6 – Framebuffer driver implementation**

<img width="587" height="766" alt="Task 3 sc" src="https://github.com/user-attachments/assets/520b59b2-3da6-4b84-b1ae-a502b6475b58" />

<img width="568" height="750" alt="Task 3sc" src="https://github.com/user-attachments/assets/f75cc1b0-620d-4b69-be5d-85fdcdde8c9e" />

<img width="372" height="221" alt="TASK 3" src="https://github.com/user-attachments/assets/62e5b523-b0a7-4b15-a949-2cacb1021d2e" />

**Figure 7 – Kernel displaying text in QEMU**

<img width="1470" height="956" alt="Screenshot 2026-12-03 at 14 32 07" src="https://github.com/user-attachments/assets/84841fef-1f5d-47a3-8748-1cc687ebd405" />

---

## 6. Build System

A Makefile has been created to automate the assembly, C compilation, linking and ISO creation process.

The build system currently includes rules for:

- Assembling the bootloader.
- Compiling the C kernel.
- Linking the object files into the kernel ELF.
- Copying the kernel into the GRUB ISO directory.
- Generating the bootable ISO.
- Running the operating system in QEMU.
- Cleaning generated build files.

The build process will be verified as Task 2 progresses.

---

## 7. References

- *The Little Book of OS Development*, Chapters 1–4.
- UWE Operating Systems – Worksheet 2 Part 1.
