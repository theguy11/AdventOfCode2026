#include<fstream>
#include<iostream>
#include<string>

int main(){
    std::ifstream file("input.txt");


    int position_row = 0;
    int total = 0;
    int order[6] = {0, 5, 4, 3, 2, 1};
    int counts[6] = {};
    std::string colors = "roygbv";

    if(!file.is_open()){
        std::cerr << "can't open file";
        return 1;
    }

    std::string program;
    std::getline(file, program);

    for(char c : program){
       counts[colors.find(c)]++;
    }

    for(int step =0; step < 6; step++){
        int target_col = order[step];
        if(counts[target_col] ==0) continue;
        int diff = target_col - position_row;

        if(diff <= 0){
            diff += 6;
        }
        

        total += diff;
        total += 6 * (counts[target_col] - 1);
        position_row = target_col;
    }

    file.close();
    std::cout << total << "total";
    

}