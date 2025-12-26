# Task 1: Shift Operations
# Load immediate value
li t0, 4

# Logical Left Shift (4 << 1 = 8)
slli t2, t0, 1

# Logical Right Shift (4 >> 1 = 2)
srli t3, t0, 1

# Arithmetic Right Shift (4 >> 1 = 2)
# Note: For positive numbers, SRLI and SRAI produce the same result.
srai t4, t0, 1




# --- beq scenario ---
li s0, 20
li s1, 5

slli s1, s1, 2      # s1 = 5 << 2 = 20

beq s0, s1, target_beq

# The next two instructions are skipped
addi t0, zero, 1
addi t1, zero, 2

target_beq:
add s1, s0, s1      # s1 = 20 + 20 = 40


# --- bne scenario ---
li s0, 20
li s1, 5

slli s1, s1, 2      # s1 = 20

# Branch is NOT taken because 20 == 20 (they are NOT "not equal")
bne s0, s1, target_bne

# These instructions ARE executed this time
addi t2, zero, 10
addi t3, zero, 20

target_bne:
add s1, s0, s1      # s1 = 20 + 20 = 40



# Task 3: Unconditional Jumps
# Setup: Load some initial values to observe the change
li s0, 15
li s1, 10

# 1. Use the j instruction to jump directly to the target label
j target

# 2. These instructions are skipped and will NEVER execute
addi s0, s0, 500    # This is skipped
mul s1, s1, s0      # This is skipped
li t0, 999          # This is skipped

target:
# 3. Perform the addition at the target label
add s1, s0, s1      # s1 = 15 + 10 = 25






In this structure, the second line of code runs always, but the first line runs only if the condition is met.
# Setup initial values
li s0, 10    # apples = 10
li s1, 10    # oranges = 10
li s3, 5     # g = 5
li s4, 2     # h = 2

# IF (apples == oranges)
bne s0, s1, L1      # If apples != oranges, skip to L1

# f = g + h
add s2, s3, s4      # This only runs if s0 == s1

L1:
# apples = oranges - h
sub s0, s1, s4      # This runs regardless






In this structure, the program must choose either the "If block" or the "Else block," but never both. We use a jump (j) to skip the Else block if the If block was executed.
# Setup initial values
li s0, 10    # apples
li s1, 12    # oranges
li s3, 5     # g
li s4, 2     # h

# if (apples == oranges)
bne s0, s1, L1      # If NOT equal, jump to ELSE block (L1)

# --- IF block ---
add s2, s3, s4      # f = g + h
j L2                # Jump to end (skip ELSE block)

L1:
# --- ELSE block ---
sub s0, s1, s4      # apples = oranges - h

L2:
# End of structure








# Task 5: While Loop (2^x = 128)

# --- Initialization ---
li s0, 1        # pow = 1
li s1, 0        # x = 0
li t0, 128      # constant for comparison

loop:
# 1. Multiply pow by 2 (Shift Left Logical)
# pow = pow * 2 is same as pow << 1
slli s0, s0, 1

# 2. Increment x by 1
addi s1, s1, 1

# 3. Check condition: if (pow != 128) repeat loop
# bne compares s0 (pow) and t0 (128)
bne s0, t0, loop

done:
# Loop exits here when s0 == 128
# Final result: s1 (x) should be 7






# Task 6: For Loop (Sum of 0 to 9)

# --- Initialize Variables ---
li s1, 0        # sum = 0
li s0, 0        # i = 0
li t0, 10       # constant 10 for loop condition

loop:
# 1. Check if i >= 10. If true, jump to done
# bge (Branch if Greater than or Equal)
bge s0, t0, done

# 2. execute sum = sum + i
add s1, s1, s0

# 3. Increment i by 1
addi s0, s0, 1

# 4. Jump back to the beginning
j loop

done:
# Loop exits here when i = 10
# Final result in s1 (sum) should be 45 (0+1+2+3+4+5+6+7+8+9)