#include <iostream>
#include <fstream>
#include <string>

class Address {
private:
    std::string city;
    std::string street;
    int house{};
    int apartament{};
public:
    Address(std::string_view setCity, std::string_view setStreet, int setHouse, int setApartament
    ) : city{ setCity }, street{ setStreet }, house{ setHouse }, apartament{ setApartament }
    {}
    std::string getCity() const{
        return city;
    }
    std::string get_output_address() const{
        return city + ", " + street + ", " + std::to_string(house)  + ", " + std::to_string(apartament);
    }
};

void sort(Address** addresses, int size){
    for (int i{}; i < size - 1; ++i){
        for (int j{}; j < size - i - 1; ++j){
            if (addresses[j] -> getCity() > addresses[j + 1] -> getCity()){
                Address* var = addresses[j];
                addresses[j] = addresses[j + 1];
                addresses[j + 1] = var;
            }
        }
    }
}
int main(){
    std::ifstream in("in.txt");
    std::ofstream out("out.txt");

    if (in.is_open() && out.is_open()){
        int N{};
        in >> N;
        in.ignore();

        Address** addresses = new Address*[N];
        for (int i{}; i < N; ++i){
            std::string city, street;
            int house, apartament;

            std::getline(in, city);
            std::getline(in, street);
            in >> house >> apartament;
            in.ignore();
            addresses[i] = new Address(city, street, house, apartament);
        }    
        sort(addresses, N);
        out << N << '\n';
        for (int i{}; i < N; ++i){
            out << addresses[i] -> get_output_address() << '\n';
            delete addresses[i];
        }
        delete [] addresses;
        
    }
    return EXIT_SUCCESS;
}