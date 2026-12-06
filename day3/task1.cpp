#include<fstream>
#include<iostream>
#include<vector>

int main(){

    std::vector<std::string> map_storing;
    std::ifstream file("input.txt");

    if(!file.is_open()){
        std::cerr << "can not open file";
        return 1;
    }

    std::string map;
    while(std::getline(file, map)){
        map_storing.push_back(map);
    }

    int count = 0;
    int rows = map_storing.size();
    int cols = map_storing[0].size();

    for(int row = 0; row < rows; row++){
        for(int col = 0; col < cols; col++){
            for(int gap = 1; row + gap < rows && col + gap < cols; gap++){
                if(map_storing[row][col] == '#' &&
                   map_storing[row][col+gap] == '#' &&
                   map_storing[row + gap][col] == '#' &&
                   map_storing[row + gap][col + gap] == '#'){
                    count++;

                }
            }
        }
    }

    std::cout << count;

    
}