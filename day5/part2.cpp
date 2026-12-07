#include<fstream>
#include<string>
#include<vector>
#include<iostream>
#include<set>
long long press_button(long long value, const std::string& button){

    if(button == "oct"){
        long long result = 0;
        long long place = 1;
        while(value > 0){
            result += (value % 8) * place;
            place *= 10;
            value /= 8;
        }
        return result;
    }
    else if(button == "bksp"){
        return value / 10;
    }
    else if(button[0] == '*'){
        return value * std::stoll(button.substr(1));
    }
    else if(button[0] == '/'){
        return value / std::stoll(button.substr(1));
    }
    else if(button.find("->") != std::string::npos){
        std::string s = std::to_string(value);
        char from = button[0];
        char to = button[button.size()-1];
        for(char& c : s){
            if(c == from) c=to;
        }
        return std::stoll(s);
    }
    else {
        if(value == 0) return std::stoll(button);
        return std::stoll(std::to_string(value) + button);
    }
}

int main(){
    std::ifstream file("input.txt");
    std::string buttons;
    std::vector<std::string> buttons_storing;

    while(file >> buttons){
        buttons_storing.push_back(buttons.substr(1, buttons.size()-2));
        
    }
    std::set<long long> reachable = {0};

    while(true){
        std::set<long long> next = reachable;
        for(long long v : reachable){
            for(const std::string& b : buttons_storing){
                long long result = press_button(v, b);
                if(result > 9999) result = v; 
                next.insert(result);
            }
        }
        if(next.size() == reachable.size()) break;
        reachable = next;
    }

    long long sum = 0;
    for(long long v : reachable){
        sum += v;
    }
    std::cout << sum << "\n";
}

