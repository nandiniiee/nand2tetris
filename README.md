# Nand2Tetris — Building a Computer from First Principles

A collection of implementations and projects exploring the construction of a complete computer system from fundamental logic gates to higher-level computational abstractions.

Based on **The Elements of Computing Systems** by Noam Nisan and Shimon Schocken, this repository explores how hardware and software components come together to form a working computer system.

The projects follow a bottom-up approach, starting with basic Boolean logic and progressively building arithmetic units, memory systems, processors, assemblers, virtual machines, and higher-level software components.

## Project Overview

The repository covers the fundamental layers of computer construction:

- Digital logic and Boolean algebra
- Arithmetic and logical circuits
- Sequential logic and memory organization
- Machine-level programming
- Computer architecture and CPU design
- Assembly language and instruction translation
- Virtual machine implementation
- High-level programming language concepts
- Compiler construction
- Operating system fundamentals

## Project Modules

### Project 1: Boolean Logic

Construction of fundamental logic gates using NAND gates as the basic building block.

Concepts:
- Boolean algebra
- NAND-based logic construction
- Combinational circuits
- Multiplexers and demultiplexers
- Multi-bit logic operations

### Project 2: Boolean Arithmetic

Building arithmetic circuits and understanding how processors perform mathematical operations.

Concepts:
- Half adders and full adders
- Binary addition
- Arithmetic logic units (ALU)
- Two's complement representation
- Arithmetic and logical operations

### Project 3: Sequential Logic

Exploring circuits that maintain and update state over time.

Concepts:
- Flip-flops
- Registers
- Memory elements
- RAM architecture
- Sequential circuit design
- Program counter

### Project 4: Machine Language

Understanding how computers execute low-level instructions.

Concepts:
- Machine instruction representation
- Binary instruction encoding
- Assembly programming
- Memory access
- Control flow and branching

### Project 5: Computer Architecture

Combining previously developed hardware components to construct a complete computer architecture.

Concepts:
- CPU datapath
- Instruction decoding
- Control logic
- Memory organization
- CPU execution cycle
- Integration of processor components

### Project 6: Assembler

Exploring the translation of assembly language into binary machine instructions.

Concepts:
- Assembly language parsing
- Symbol tables
- Label resolution
- Instruction encoding
- Symbolic and numeric addressing

### Project 7: Virtual Machine I — Stack Arithmetic

Understanding stack-based virtual machine execution and translating arithmetic operations into lower-level instructions.

Concepts:
- Stack-based computation
- Arithmetic and logical VM commands
- Memory segments
- Stack manipulation
- VM-to-assembly translation

### Project 8: Virtual Machine II — Program Control

Extending the virtual machine implementation to support program flow and function execution.

Concepts:
- Conditional branching
- Labels and jumps
- Function calls and returns
- Stack frame management
- Program execution flow

### Project 9: High-Level Language

Exploring high-level programming through the Jack programming language.

Concepts:
- Variables and expressions
- Control structures
- Functions and methods
- Classes and objects
- Object-oriented programming fundamentals

### Project 10: Compiler I — Syntax Analysis

Exploring the front end of a compiler through lexical and syntactic analysis.

Concepts:
- Tokenization
- Lexical analysis
- Grammar and syntax
- Recursive-descent parsing
- Parse tree generation
- XML-based syntax representation

### Project 11: Compiler II — Code Generation

Extending the compiler to translate high-level Jack programs into virtual machine instructions.

Concepts:
- Symbol tables
- Scope management
- Semantic analysis
- Variable and identifier resolution
- Expression compilation
- VM code generation

### Project 12: Operating System

Exploring the software abstractions required to support applications running on the constructed computer.

Concepts:
- Memory management
- Mathematical operations
- String and array manipulation
- Input/output abstractions
- Screen and keyboard interfaces
- System-level services


## References

- [Nand2Tetris Official Website](https://www.nand2tetris.org/)
- [The Elements of Computing Systems — Noam Nisan and Shimon Schocken](https://mitpress.mit.edu/9780262640688/the-elements-of-computing-systems/)
