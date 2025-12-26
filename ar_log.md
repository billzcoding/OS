Task 1: Sum of Three IntegersThis program loads three immediate values into registers and calculates their sum.Code snippet# Task 1: Sum of three integers
li t0, 10          # Load first integer (e.g., 10) into t0
li t1, 20          # Load second integer (e.g., 20) into t1
li t2, 30          # Load third integer (e.g., 30) into t2
add t3, t0, t1     # t3 = t0 + t1
add t3, t3, t2     # t3 = t3 + t2 (Final sum in t3)



Task 2:
# Task 2: High-Level Code Translation

# Step 1: Initialize values so we can see the math work
li s1, 50          # b = 50
li s2, 20          # c = 20
li s4, 10          # g = 10
li s5, 10          # h = 10
li s6, 5           # i = 5
li s7, 5           # j = 5

# 1) a = b - c
sub s0, s1, s2     # s0 = 50 - 20 (Result: 30)

# 2) f = (g + h) - (i + j)
add t0, s4, s5     # t0 = g + h   (10 + 10 = 20)
add t1, s6, s7     # t1 = i + j   (5 + 5 = 10)
sub s3, t0, t1     # s3 = t0 - t1 (20 - 10 = 10)



Task 3: Multiplication ($3 \times -17$)In RISC-V, the mul instruction is part of the M-extension. If your simulator supports it, use this:Code snippet# Task 3: Multiply 3 by -17
li t0, 3           # Multiplicand
li t1, -17         # Multiplier
mul t3, t0, t1     # t3 = t0 * t1 (Result: -51)




Task 4: Division ($-50 \div 3$)We use div for the quotient and rem for the remainder.Code snippet# Task 4: Divide -50 by 3
li t0, -50         # Dividend
li t1, 3           # Divisor

div t2, t0, t1     # t2 = quotient  (-50 / 3 = -16)
rem t3, t0, t1     # t3 = remainder (-50 % 3 = -2)








.data
    num1: .word 15        # Label 'num1' points to 4 bytes in RAM holding 15
    num2: .word 10        # Label 'num2' points to 4 bytes in RAM holding 10
    result: .word 0       # Label 'result' points to 4 bytes in RAM holding 0

.text
    la s1, num1           # Load address of num1 into s1
    la s2, num2           # Load address of num2 into s2
    la s3, result         # Load address of result into s3

    lw t0, 0(s1)          # Load the value 15 from RAM into register t0
    lw t1, 0(s2)          # Load the value 10 from RAM into register t1

    add t2, t0, t1        # Add t0 + t1 = 25

    sw t2, 0(s3)          # Store the value 25 back into RAM at 'result'


                



.data
    my_array: .word 10, 20, 30    # Defines 3 integers in a row

.text
main:
    la s1, my_array      # s1 = Address of the first element (index 0)

    lw t0, 0(s1)         # Load 10 (index 0) into t0
    lw t1, 4(s1)         # Load 20 (index 1) into t1 (offset by 4 bytes)
    lw t2, 8(s1)         # Load 30 (index 2) into t2 (offset by 8 bytes)

    add t3, t0, t1       # 10 + 20 = 30
    add t3, t3, t2       # 30 + 30 = 60







# Task 1: Store a 32-bit constant
# Let's load 0x12345678
lui t0, 0x12345        # Load upper 20 bits (0x12345000)
addi t0, t0, 0x678     # Add lower 12 bits (Result: 0x12345678)




# Task 2: Arithmetic Instructions
li t0, 100             # Load 100 into t0
li t1, 20              # Load 20 into t1
li t2, 5               # Load 5 into t2
li t3, 2               # Load 2 into t3

add s0, t0, t1         # s0 = 100 + 20 = 120
sub s1, t0, t1         # s1 = 100 - 20 = 80
mul s2, t2, t3         # s2 = 5 * 2 = 10
div s3, t1, t2         # s3 = 20 / 5 = 4





# Task 3: Arithmetic and Data Transfer
.data
val1: .word 40         # First integer in memory
val2: .word 10         # Second integer in memory
res:  .word 0          # Space for result

.text
la s1, val1            # Address of val1
la s2, val2            # Address of val2
la s3, res             # Address of result

lw t0, 0(s1)           # Load 40 into t0
lw t1, 0(s2)           # Load 10 into t1

add t2, t0, t1         # t2 = 40 + 10 = 50

sw t2, 0(s3)           # Store 50 into 'res' in memory



# Task 4: Bitwise Logical Operations
li t0, 0x0F            # 0000...1111 in binary
li t1, 0x05            # 0000...0101 in binary

and s0, t0, t1         # Bitwise AND (Result: 0x05)
andi s1, t0, 2         # Bitwise AND immediate

or s2, t0, t1          # Bitwise OR  (Result: 0x0F)
ori s3, t0, 1          # Bitwise OR immediate

xor s4, t0, t1         # Bitwise XOR (Result: 0x0A)
xori s5, t0, 3         # Bitwise XOR immediate

# Bitwise NOT (Flip all bits of t0)
xori s6, t0, -1        # NOT t0 (All 0s become 1s, 1s become 0s)






