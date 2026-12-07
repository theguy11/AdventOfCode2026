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

    std::map<int, int>& from_c = corner_dist[0];
    int side = 0;
    for(auto& [light, d] : from_c){
        if(d > side) side = d;
    }
    side /= 2;

    int a = -1;
    for(int i = 1; i < corner_dist.size(); i++){
        if(from_c[corners[i]] == side) a = i;
    }
    std::map<int, int>& from_a = corner_dist[a];

    std::map<int, long long> row, col;
    for(auto& [light, neighbors] : wires){
        row[light] = (from_c[light] - from_a[light] + side) / 2;
        col[light] = from_c[light] - row[light];
    }

    long long gx[4] = {0, 47, 29, 56};
    long long gy[4] = {0, 30, 59, 35};
    int target = 2026;

    long long dr2 = row[2] - row[1], dc2 = col[2] - col[1];
    long long dr3 = row[3] - row[1], dc3 = col[3] - col[1];
    long long D = dr2 * dc3 - dr3 * dc2;

    long long ux = (gx[2] - gx[1]) * dc3 - (gx[3] - gx[1]) * dc2;
    long long uy = (gy[2] - gy[1]) * dc3 - (gy[3] - gy[1]) * dc2;
    long long vx = dr2 * (gx[3] - gx[1]) - dr3 * (gx[2] - gx[1]);
    long long vy = dr2 * (gy[3] - gy[1]) - dr3 * (gy[2] - gy[1]);

    long long dr = row[target] - row[1];
    long long dc = col[target] - col[1];

    long long x = gx[1] + (dr * ux + dc * vx) / D;
    long long y = gy[1] + (dr * uy + dc * vy) / D;

    std::cout << x << "," << y << "\n";
}
