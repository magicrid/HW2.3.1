#include <iostream>
#include <string>
#include <fstream>

class address
{
private:
    std::string city;
    std::string street;
    int house;
    int flat;

public:
    address(std::string city, std::string street, int house, int flat)
        : city(city), street(street), house(house), flat(flat) {}

    std::string get_output_address()
    {
        return city + ", " + street + ", " + std::to_string(house) + ", " + std::to_string(flat);
    }

};

int main()
{
    setlocale(LC_ALL, "RU");

    std::ifstream fin("in.txt");
    if (!fin.is_open())
    {
        std::cout << "Не удалось открыть файл in.txt" << std::endl;
        return EXIT_FAILURE;
    }

    std::ofstream fout("on.txt");
    if (!fout.is_open())
    {
        std::cout << "Не удалось открыть файл out.txt" << std::endl;
        return EXIT_FAILURE;
    }

    int size{};
    std::string city, street;			
    int house{}, flat{};

    fin >> size;
    address** address_mass = new address*[size];

    for (int i = 0; i < size; i++) 
    {				
        fin >> city;
        fin >> street;
        fin >> house;
        fin >> flat;
        
        address_mass[i] = new address(city, street, house, flat);
    }

    fin.close();

    fout << size << std::endl;

    for (int i = size - 1; i >= 0; i--) 
    {			
        fout << (*address_mass[i]).get_output_address() << std::endl;
    }

    fout.close();

    for (int i = 0; i < size; i++) 
    {
        delete address_mass[i];
    }
    delete[] address_mass;

    return EXIT_SUCCESS;
}