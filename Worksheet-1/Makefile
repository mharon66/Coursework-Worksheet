BUILD = build
SRC = src

PROGRAMS = task1 task1_2 task2 task2_2 Task2_3

all: $(PROGRAMS)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/asm_io.o: $(SRC)/ASM/asm_io.asm $(SRC)/ASM/asm_io.inc | $(BUILD)
	nasm -I $(SRC)/ASM/ -f elf $< -o $@

$(BUILD)/driver.o: $(SRC)/driver.c | $(BUILD)
	gcc -m32 -c $< -o $@

task1: $(SRC)/Task1/task1.asm $(BUILD)/asm_io.o $(BUILD)/driver.o
	nasm -I $(SRC)/ASM/ -I $(SRC)/ -f elf $< -o $(BUILD)/task1.o
	gcc -m32 -no-pie $(BUILD)/task1.o $(BUILD)/asm_io.o $(BUILD)/driver.o -o $@

task1_2: $(SRC)/Task1/task1_2.asm $(BUILD)/asm_io.o $(BUILD)/driver.o
	nasm -I $(SRC)/ASM/ -I $(SRC)/ -f elf $< -o $(BUILD)/task1_2.o
	gcc -m32 -no-pie $(BUILD)/task1_2.o $(BUILD)/asm_io.o $(BUILD)/driver.o -o $@

task2: $(SRC)/Task2/task2.asm $(BUILD)/asm_io.o $(BUILD)/driver.o
	nasm -I $(SRC)/ASM/ -I $(SRC)/ -f elf $< -o $(BUILD)/task2.o
	gcc -m32 -no-pie $(BUILD)/task2.o $(BUILD)/asm_io.o $(BUILD)/driver.o -o $@

task2_2: $(SRC)/Task2/task2_2.asm $(BUILD)/asm_io.o $(BUILD)/driver.o
	nasm -I $(SRC)/ASM/ -I $(SRC)/ -f elf $< -o $(BUILD)/task2_2.o
	gcc -m32 -no-pie $(BUILD)/task2_2.o $(BUILD)/asm_io.o $(BUILD)/driver.o -o $@

Task2_3: $(SRC)/Task2/Task2_3.asm $(BUILD)/asm_io.o $(BUILD)/driver.o
	nasm -I $(SRC)/ASM/ -I $(SRC)/ -f elf $< -o $(BUILD)/Task2_3.o
	gcc -m32 -no-pie $(BUILD)/Task2_3.o $(BUILD)/asm_io.o $(BUILD)/driver.o -o $@

clean:
	rm -rf $(BUILD) $(PROGRAMS)

.PHONY: all clean
