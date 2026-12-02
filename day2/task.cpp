#include<fstream>
#include<iostream>
#include<string>

int main(){
    std::ifstream file("input.txt");


    int position_row = 0;
    int total = 0;
    std::string colors = "roygbv";

    if(!file.is_open()){
        std::cerr << "can't open file";
        return 1;
    }

    std::string program;
    std::getline(file, program);

    for(char c : program){
        int target_col = colors.find(c);
        int diff = target_col - position_row;

        if(diff <= 0){
            diff += 6;
        }
        total += diff;
        position_row = target_col;
    }

    file.close();
    std::cout << total;
    

}