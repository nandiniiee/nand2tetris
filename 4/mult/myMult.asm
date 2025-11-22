// This file is part of www.nand2tetris.org
// and the book "The Elements of Computing Systems"
// by Nisan and Schocken, MIT Press.
// File name: projects/4/Mult.asm

// Multiplies R0 and R1 and stores the result in R2.
// (R0, R1, R2 refer to RAM[0], RAM[1], and RAM[2], respectively.)
// The algorithm is based on repetitive addition.

//// Replace this comment with your code.
@2
M=0
@0
D=M
@INFINITE_LOOP
D; JEQ
@1
D=M
@INFINITE_LOOP
D;JEQ
@0
D=M
@3
M=D
(LOOP)
@1
D=M
@2
M=D+M
@3
M=M-1
D=M
@LOOP
D;JGT
(INFINITE_LOOP)
@INFINITE_LOOP
0;JMP
