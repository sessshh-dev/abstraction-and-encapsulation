#include <iostream>
#include <fstream>
#include <string>

class Address{
private:
    std::string city;
    std::string street;
    int house{};
    int apartament{};

public:
    Address(std::string_view setCity, std::string_view setStreet, int setHouse, int setApartament
    ) : city{ setCity }, street{ setStreet }, house{ setHouse }, apartament{ setApartament }
    {}

    std::string get_output_address() const{
        return city + ", " + street + ", " + std::to_string(house)  + ", " + std::to_string(apartament);
    }
};

int main(){

    std::ifstream in("in.txt");
    std::ofstream out("out.txt");

    if ( in.is_open() && out.is_open() ){
        int N;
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

        out << N <<'\n';
        for (int i{N -1}; i >= 0; --i){
            out << addresses[i] -> get_output_address() << '\n';
            delete addresses[i];
        }
        delete[] addresses;
    }

    return EXIT_SUCCESS;
}
