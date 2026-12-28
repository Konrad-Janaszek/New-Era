#include <iostream>
#include <string>
#include <unordered_map>
#include <fstream> // we must include this for file parsing (file stream)
#include <vector>

using namespace std;

// This will be a very simple tool for learning ARM assembly
// Based on ARMv5TE architecture

// Will show potential students the most fundamental parts without daunting details.

// Goal: Make it run faster than Webarm used during CSU33D01 lectures.
// This includes:
// - faster compiling
// - faster stepping between instructions

// Goal: More modern program visuals that improve readability.

class Register
{
private:
    int value;

public:
    Register()
        {value = 0;}

    int return_value()
        {return value;}

    void load_value(int v)
        {value = v;}
    
};
class Instruction
{
private:
    std::string i;
    // void(*function)();

public:
    Instruction() : i("\0") {} // constructors
    Instruction(std::string opcode) : i(opcode) {}
    ~Instruction() {} // destructor

    std::string return_instuction()
    {
        return i;
    }

    // void call_function()
    // {
    //     function();
    // }
};


int read_instruction(std::ifstream& inFile, string& instruct, string& dest, string& op1, string& op2);
// returns -1 if end of file
// returns -2 if last line is empty
// returns 1 if instruction line read correctly
int read_all_instructions(std::ifstream& inFile, vector<string>& instructions, vector<string>& destinations, vector<string>& operands1, vector<string>& operands2);
// returns -1 if end of file (function performed correctly)
// returns 1 some error occurerd and end of file not reached
void perform_instruction(string instruct, string destination, string operand1, string operand2);
void perform_all_instructions(vector<string>& instructions, vector<string>& destinations, vector<string>& operands1, vector<string>& operands2);
bool test_all_instructions(vector<string> instructions, vector<string> destinations, vector<string> operands1, vector<string> operands2);
bool test_operands(vector<string> operands);
void mov(int destination, int operand1);
void ldr(int destination, int operand1);
void add(int destination, int operand1, int operand2);
void sub(int destination, int operand1, int operand2);
void mul(int destination, int operand1, int operand2);
void print_registers();
bool is_number(const string& s);

Register registers[16];

unordered_map<string, Instruction> instruction_set = {
    {"MOV", Instruction("MOV")},
    {"LDR", Instruction("LDR")},
    {"ADD", Instruction("ADD")},
    {"SUB", Instruction("SUB")},
    {"MUL", Instruction("MUL")}
};

int main()
{
    ifstream file("program.txt"); // input file stream
    if(!file.is_open())           // file opening error handling
    {
        cerr << "Error opening the file!" << endl;
        return 1;
    }

    // cout << "R0: " << registers[0].return_value() << endl;
    // cout << "R1: " << registers[1].return_value() << endl;
    // cout << "R2: " << registers[2].return_value() << endl;
    // cout << "R3: " << registers[3].return_value() << endl;

    vector<string> instructions, destinations, operands1, operands2;

    read_all_instructions(file, instructions, destinations, operands1, operands2);

    bool error = test_all_instructions(instructions, destinations, operands1, operands2);

    if(!error)
    {
        perform_all_instructions(instructions, destinations, operands1, operands2);
        print_registers();
    }
    else
    {
        cout << "Program execution failed. Correct the errors above." << endl;
    }


    return 0;
}

int read_instruction(std::ifstream& inFile, string& instruct, string& dest, string& op1, string& op2)
{
    char character;
    bool empty_line = true;
    vector<char> instruction, destination, operand1, operand2;

    while((character = inFile.get()) != EOF && character != ' ')
    {
        instruction.push_back(character);
        
        if(character == '\n')
            if(inFile.peek() != EOF)
                return -2;
            else
                return -1;
    }
    while((character = inFile.get()) != EOF && character != ',')
    {
        if(character != ' ')
            {destination.push_back(character);}
    }
    while((character = inFile.get()) != EOF && character != '\n' && character != ',')
    {
        if(character != ' ')
            {operand1.push_back(character);}
    }
   
    if(character == '\n' || inFile.eof())
    {
        op2 = "-1";
    }
    else
    {
        while((character = inFile.get()) != EOF && character != ',' && character != '\n')
        {
            if(character != ' ')
                {operand2.push_back(character);}
        }

        string op2_alias(operand2.begin(), operand2.end());
        op2 = op2_alias;
    }

    string instruct_alias(instruction.begin(), instruction.end()); // copying vector of characters to string
    string dest_alias(destination.begin(), destination.end());
    string op1_alias(operand1.begin(), operand1.end());

    instruct = instruct_alias;
    dest = dest_alias;
    op1 = op1_alias;

    if(inFile.eof())
        return -1;
    else  
        return 1;
    
}
int read_all_instructions(std::ifstream& inFile, vector<string>& instructions, vector<string>& destinations, vector<string>& operands1, vector<string>& operands2)
{
    string instruct, destination, operand1, operand2;
    int program_status;
    bool empty_last_line = false;

    program_status = read_instruction(inFile, instruct, destination, operand1, operand2);
    if(program_status == -2 || program_status == -1)
        empty_last_line = true;

    while(program_status != -1)
    {
        if(!empty_last_line)
        {
            instructions.push_back(instruct);
            destinations.push_back(destination);
            operands1.push_back(operand1);
            operands2.push_back(operand2);
        }
        
        program_status = read_instruction(inFile, instruct, destination, operand1, operand2);
        //cout << program_status << endl;
        if(program_status == -2 || program_status == -1)
            empty_last_line = true;
        else
            empty_last_line = false;
    }
    if(!empty_last_line)
    {
        instructions.push_back(instruct);
        destinations.push_back(destination);
        operands1.push_back(operand1);
        operands2.push_back(operand2);
    }

    return program_status;
}

void perform_instruction(string instruct, string destination, string operand1, string operand2)
{
    string function;
    if(instruction_set.find(instruct) != instruction_set.end())
        function = instruction_set[instruct].return_instuction();

    string destination_alias = destination.substr(1);
    int register_destination = stoi(destination_alias);

    string operand1_type = operand1.substr(0,1);
    int op1;

    if(operand1_type == "#") // checking if it's an immediate operand or a register operand
        op1 = stoi(operand1.substr(1));
    else if(operand1_type == "R")
    {
        int i = stoi(operand1.substr(1));
        op1 = registers[i].return_value();
    }
    else
    {
        cout << "Error 1: Incorrect operation!";
        return;
    }

    int op2;
    string operand2_type;
    if(operand2 != "-1")
    {
        operand2_type = operand2.substr(0,1);

        if(operand2_type == "#")
            {op2 = stoi(operand2.substr(1));}
        else if(operand2_type == "R")
        {
            int i = stoi(operand2.substr(1));
            op2 = registers[i].return_value();
        }
        else
        {
            cout << "Error 1: Incorrect operation!";
            return;
        }
    }


    if(function == "MOV")
        {mov(register_destination, op1);}
    else if(function == "ADD")
        {add(register_destination, op1, op2);}
    else if(function == "SUB")
        {sub(register_destination, op1, op2);}
    else if(function == "LDR")
        {ldr(register_destination, op1);}
    else if(function == "MUL")
        {mul(register_destination, op1, op2);}
    // else
    // {
    //     cout << "Instruction: \"" << function << "\" does not exist!" << endl;
    // }
}
void perform_all_instructions(vector<string>& instructions, vector<string>& destinations, vector<string>& operands1, vector<string>& operands2)
{
    for(int i = 0; i < instructions.size(); i++)
    {
        perform_instruction(instructions[i], destinations[i], operands1[i], operands2[i]);
    }
}

bool test_all_instructions(vector<string> instructions, vector<string> destinations, vector<string> operands1, vector<string> operands2)
{
    int size = instructions.size();
    bool error = false;

    for(int i = 0; i < size; i++)
    {
        string prefix = destinations[i].substr(0, 1);
        if(prefix != "R")
        {
            cout << "Error 2: Incorrect prefix in: " << destinations[i] << endl;
            error = true;
        }

        bool number = is_number(destinations[i].substr(1));
        if(!number)
        {
            cout << "Error 3: Invalid register: " << destinations[i] << endl;
            error = true;
        }
        else
        {
            int r = stoi(destinations[i].substr(1));
            if((r < 0) || (r > 15))
            {
                cout << "Error 3: Invalid register: " << destinations[i] << endl;
                error = true;
            }
        }

        if(instruction_set.find(instructions[i]) == instruction_set.end())
        {
            cout << "Error 1: Instruction: \"" << instructions[i] << "\" does not exist!" << endl;
            error = true;
        }
    }

    bool e = test_operands(operands1);
    bool e1 = test_operands(operands2);
    if(e || e1)
        error = true;

    return error;
}
bool test_operands(vector<string> operands)
{
    int size = operands.size();
    bool error = false;

    for(int i = 0; i < size; i++)
    {
        if(operands[i] == "-1")
            continue;

        string prefix = operands[i].substr(0, 1);

        if((prefix != "R") && (prefix != "#"))
        {
            cout << "Error 2: Incorrect prefix in: " << operands[i] << endl;
            error = true;
        }
        
        bool number = is_number(operands[i].substr(1));
        //cout << number << endl;
        if(!number)
        {
            cout << "Error 3: Invalid register: " << operands[i] << endl;
            error = true;
        }
        else
        {
            int r = stoi(operands[i].substr(1));
            if((prefix == "R") && ((r < 0) || (r > 15)))
            {
                cout << "Error 3: Invalid register: " << operands[i] << endl;
                error = true;
            }
        }
    }
    return error;
}

bool is_number(const string& s)
{
    int l = s.length();

    for(int i = 0; i < l; i++)
    {
        char c = s[i];
        if((c < 48 || c > 57) && (c != 45 && i != 0))
            return false;
    }
    return true;
}

void mov(int destination, int operand1)
{
    registers[destination].load_value(operand1);
}
void ldr(int destination, int operand1)
{
    registers[destination].load_value(operand1);
}
void add(int destination, int operand1, int operand2)
{
    registers[destination].load_value(operand1 + operand2);
}
void sub(int destination, int operand1, int operand2)
{
    registers[destination].load_value(operand1 - operand2);
}
void mul(int destination, int operand1, int operand2)
{
    registers[destination].load_value(operand1 * operand2);
}

void print_registers()
{
    cout << "R0: " << registers[0].return_value() << " R1: " << registers[1].return_value() << " R2: " << registers[2].return_value() << " R3: " << registers[3].return_value() << endl;
}
