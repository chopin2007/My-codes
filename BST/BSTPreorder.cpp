#include<iostream>
#include<string>
#include<sstream>
#include<vector>
#include<stack>
#include<climits>

int main(){
    std::string input;
    std::getline(std::cin,input);
    std::stringstream ss(input);
    std::vector<int> arr;
    std::string element;
    while(std::getline(ss,element,' ')){
        arr.push_back(std::stoi(element));
    }
    std::stack<int> s;
    int lower=INT_MIN;
    for(int i=0;i<arr.size();i++){
        while(!s.empty() && s.top()<arr[i]){
            lower=s.top();
            s.pop();
        }
        if(arr[i]<=lower){
            std::cout << "false" << std::endl;
            return 0;
        }
        s.push(arr[i]);
    }
    std::cout << "true" << std::endl;
    return 0;
}