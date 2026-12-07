#include<fstream>
#include<string>
#include<sstream>
#include<vector>
#include<map>
#include<queue>
#include<iostream>

std::map<int, int> distances_from(int start, std::map<int, std::vector<int>>& wires){
    std::map<int, int> dist;
    std::queue<int> to_visit;

    dist[start] = 0;
    to_visit.push(start);

    while(!to_visit.empty()){
        int light = to_visit.front();
        to_visit.pop();

        for(int neighbor : wires[light]){
            if(dist.count(neighbor) == 0){
                dist[neighbor] = dist[light] + 1;
                to_visit.push(neighbor);
            }
        }
    }
    return dist;
}

int main(){
    std::ifstream file("input.txt");
    std::string line;
    std::map<int, std::vector<int>> wires;

    while(std::getline(file, line)){
        if(!line.empty() && line.back() == '\r') line.pop_back();
        if(line.empty()) continue;

        int dash = line.find('-');
        int light = std::stoi(line.substr(0, dash));

        std::stringstream rest(line.substr(dash + 1));
        std::string other;
        while(std::getline(rest, other, ',')){
            int o = std::stoi(other);
            wires[light].push_back(o);
            wires[o].push_back(light);
        }
    }

    std::vector<int> corners;
    for(auto& [light, neighbors] : wires){
        if(neighbors.size() == 2) corners.push_back(light);
    }

    std::vector<std::map<int, int>> corner_dist;
    for(int c : corners){
        corner_dist.push_back(distances_from(c, wires));
    }

    for(auto& [light, neighbors] : wires){
        int d = corner_dist[0][light];
        bool same = true;
        for(auto& dist : corner_dist){
            if(dist[light] != d) same = false;
        }
        if(same){
            std::cout << light << "\n";
        }
    }
}
