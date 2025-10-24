#include <iostream>
#include <Windows.h>
#include <fstream>
#include <string>



class Address
{
private:
    std::string __city;
    std::string __streеt;
    int __num_home = 0;
    int __num_apartment = 0;
    
  
public:
    Address() = default;

    Address(std::string& city,std::string& street, int& num_home, int& num_apartmet)
        :__city(city),__streеt(street),__num_home(num_home),__num_apartment(num_apartmet) { }
    
   
    void read_address(std::istream& in)
    {
        std::string temp;
        std::getline(in, __city);
        std::getline(in, __streеt);
        std::getline(in, temp);
        __num_home = stoi(temp);
        std::getline(in, temp);
        __num_apartment = stoi(temp);
        
    }
    std::string write_address() const {
        return __city + ", " + __streеt + ", " + std::to_string(__num_home) + ", " +std::to_string(__num_apartment) + ".";
    }
    const std::string& getCity() const {
        return __city;
    }
};
void selectionSort(Address* arr, int n) {
    for (int i = 0; i < n-1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (arr[j].getCity() < arr[minIndex].getCity()) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            Address temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }
}
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
   
    std::ifstream inputFile("in.txt");
    std::ofstream outputFile("out.txt");

    if (!inputFile.is_open()) {
        std::cout << "Couldn't open the file in.txt" << std::endl;
        return 1;
    }
    if (!outputFile.is_open()) {
        std::cout << "Couldn't open the file out.txt" << std::endl;
        return 1;
    }

    int N;
    inputFile >> N;
    inputFile.ignore();

    Address* addresses = new Address[N];

    for (int i = 0; i < N; ++i) {
        addresses[i].read_address(inputFile);
    }
    inputFile.close();

    selectionSort(addresses, N);

    outputFile << N << std::endl;

    for (int i = 0 ; i < N; ++i) {
        outputFile << addresses[i].write_address() << std::endl;
    }
    outputFile.close();

    delete[] addresses;


    return EXIT_SUCCESS;
}


       
     