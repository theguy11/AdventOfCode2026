#include<fstream>
#include<iostream>
#include<string>

int main(){
    std::ifstream file("input.txt");

    int total_instructions = 0;
    std::string barcode;

    while(std::getline(file, barcode)){

        int barcode_length = barcode.size();

        for(int instruction_count = 1; instruction_count <= barcode_length; instruction_count++){
            std::string instructions(instruction_count, '?');
            bool instructions_fit = true;

            for(int position = 0; position < barcode_length; position++){

                char wanted_colour = barcode[position];
                if(wanted_colour == '?') continue;       

                int slot = position % instruction_count; 
                if(instructions[slot] == '?'){
                    instructions[slot] = wanted_colour;  
                } else if(instructions[slot] != wanted_colour){
                    instructions_fit = false;            
                    break;
                }
            }

            if(instructions_fit){
                total_instructions += instruction_count;
                break;
            }
        }
    }

    std::cout << total_instructions;
}