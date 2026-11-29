#include<iostream>
#include<vector>
#include<sstream>
#include<string>
#include<climits>

int main(){
    std::string a;
    std::getline(std::cin,a);
    std::string b;
    std::getline(std::cin,b);
    std::stringstream sa(a);
    std::stringstream sb(b);
    std::vector<int> arr1;
    std::vector<int> arr2;
    std::string element1,element2;
    int suma=0;
    while(std::getline(sa,element1,' ') && std::getline(sb,element2,' ')){
        arr1.push_back(std::stoi(element1));
        arr2.push_back(std::stoi(element2));
        suma+=std::stoi(element1);
    }
    std::vector<int> arr3(arr1.size());
    for(int i=0;i<arr1.size();i++){
        arr3[i]=arr2[i]-arr1[i];
    }
    int maxsum=INT_MIN;
    int dp=arr3[0];
    for(int i=0;i<arr3.size();i++){
        dp=std::max(dp+arr3[i],arr3[i]);
        maxsum=std::max(maxsum,dp);
    }
    int res=suma+maxsum;
    std::cout << res << std::endl;
    return 0;
}