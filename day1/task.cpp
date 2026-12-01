#include<fstream>
#include<iostream>
#include<string>
#include<map>
#include<vector>
#include<algorithm>
int main() {
    std::ifstream file("input.txt");
    std::map<int, int> occurences;
    std::vector<std::pair<int,int>> sorted;


    if(!file.is_open()){
        std::cerr << "can't open file!";
        return 1;
    }

    std::string number;
    while(std::getline(file, number)){
        int n = std::stoi(number);
        occurences[n]++;
    }

    for(auto [number, times] : occurences){

        sorted.push_back({times, number});
    }
    std::sort(sorted.rbegin(), sorted.rend());
    int final = 1;
    for(int i = 0; i < 3; i++){
        final *= sorted[i].second;
        std::cout << sorted[i].second << " appears " << sorted[i].first << " times\n";  
        std::cout << final;
    }


    file.close();


}