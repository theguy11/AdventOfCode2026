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
            if(map_storing[row][col] != '#') continue;
           for(int row_gap = 0; row_gap < rows; row_gap++){
            for(int col_gap = 1; col_gap < cols; col_gap++){

                int corner_row[4] = {
                        row,
                        row + row_gap,
                        row + row_gap + col_gap,
                        row + col_gap
                    };
                int corner_col[4] = {
                        col,
                        col + col_gap,
                        col + col_gap - row_gap,
                        col - row_gap
                    };
                bool is_square = true;
                    for(int i = 0; i < 4; i++){
                        int r = corner_row[i];
                        int c = corner_col[i];
                        if(r < 0 || r >= rows || c < 0 || c >= cols) is_square = false;
                        else if(map_storing[r][c] != '#') is_square = false;
                    }

                    if(is_square) count++;
            }
        }
        }
    }

    std::cout << count;

    
}