# Assembl-Mini: An ARM Playground

## Project Status
Version: 0.1  
Status: Early Development  
Language: C++  

## Project Overview
Assembl-Mini is a simple educational ARM assembly interpreter. It implements only a small portion of the ARMv5TE architecture to keep it simple to use. I built it because the WebArm emulator my professor used was quite overwhelming at the start. I wanted to build my own tool that is appealing and approachable. Not daunting like WebArm initially was. My goals were to keep it easy to use, implement a simple interface, and have meaningful error messages that help students spot mistakes. I wanted to create an approachable learning environment for new students. 

## Current Features
Supported ARM instructions:  
•	MOV  
•	ADD  
•	SUB  
•	MUL  
•	LDR (doesn’t support memory-loading behaviour yet, only register loading)  
Supports immediate operands (e.g. #5) and register operands (e.g. R0). Implements all registers R0-R15 internally, but only displays R0-R3 for now. One operand instructions not yet supported.  

## Running the Program
Requirements:  
•	A C++ editor (e.g. VS Code).  
•	A C++ compiler (e.g. GCC or MSYS2).  
Instructions:  
Download both Assembl-Mini.cpp and program.txt. Move them into a dedicated folder. Both files must be in the same folder. Open both in your editor of choice. Compile and run Assembl-Mini (commands should be run from the project directory). I use the MSYS2 complier, so I do it using:  
g++ Assembl-Mini.cpp -o Assembl  
./Assembl  

To change the assembly program, just go into the program.txt file and write your new assembly program.  


## Example Programs  
All examples assume the registers all start at zero.
Example 1:  
MOV R0, #5  
MOV R1, #4  
ADD R2, R0, R1  

Expected results:  
R0: 5 R1: 4 R2: 9 R3: 0  

Example 2:  
MOV R0, #8  
MOV R1, #7  
MUL R2, R0, R1  

SUB R3, R0, R1  
Expected results:  
R0: 8 R1: 7 R2: 56 R3: 1  

Example 3:  
MOV R0, #18  
ADD R1, R0, #12  
MUL R2, R1, #2  

Expected results:  
R0: 18 R1: 30 R2: 60 R3: 0  

# Error Handling  
•	Tests whether used instruction is valid and supported by Assembl-Mini.  
•	Checks if a valid destination register is used.  
•	Checks if both operand 1 and operand 2 are valid by checking the prefix and the assigned value.   
•	Works properly whether empty lines are introduced between instructions or at the end of the assembly program.  

## Limitations  
Anything not shown above is not supported by Assembl-Mini yet. Such unsupported features include memory operations, branching, condition flags, condition codes and other ARM instructions. Updates will come soon.  
Instructions and registers must be capitalised.  

## Roadmap  
One of my major goals is to make this a more visually appealing application. I plan on adding a window that will display the registers and the instructions in an intuitive way.
Soon I’d like to introduce these features:  
1.	Handle both capitalised and non-capitalised ARM instructions.  
2.	Enforce which instructions need 1 or 2 operands. Flag errors if requirements not met.  
3.	Introduce commenting the program with the @ symbol.  
4.	Introduce basic memory operations through more realistic LDR and STR operations.  
5.	Add a step function feature, which executes the ARM program line by line.   
