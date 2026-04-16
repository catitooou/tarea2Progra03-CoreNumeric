#include <iostream>
#include <vector>
#include <string>
#include "core_numeric.hpp"

//Clase para demostrar los concepts
struct Punto {
    double x;

    // Para Addable
    Punto operator+(const Punto& other) const {
        return {x + other.x};
    }

    // Para Divisible
    Punto operator/(std::size_t n) const {
        return {x / n};
    }

    // Para Comparable
    bool operator>(const Punto& other) const {
        return x > other.x;
    }
};


int main(){
    std::vector<int> v {1,2,3};
    std::vector<double> d {1.0,2.0,3.0}; 

    std::cout << core_numeric::sum(v) << "\n";
    std::cout << core_numeric::mean(d) << "\n";
    std::cout << core_numeric::variance(d) << "\n";
    std::cout << core_numeric::max(d) << "\n";

    //Usando clase
    std::vector<Punto> puntos{{1},{2},{3}};

    auto s = core_numeric::sum(puntos);
    auto m = core_numeric::mean(puntos);
    auto mx = core_numeric::max(puntos); 
    /*
    Casos en los que no compila
        std::vector<std::string> vs {"a","b","c"};
    mean (vs);  -> Da error, porque no cumple Divisible
    variance(vs); ->No cumple con Addable para operaciones numericas
    max(vs);  -> Por decision no se permite
     */ 


     // PUNTO 5
    auto tr = core_numeric::transform_reduce(d, [](double x){
    return x * x;
    });
    std::cout << "transform_reduce: " << tr << "\n";

    // PUNTO 6
    std::cout << core_numeric::sum_variadic(1,2,3,4) << "\n";
    std::cout << core_numeric::mean_variadic(1.0,2.0,3.0) << "\n";
    std::cout << core_numeric::variance_variadic(1.0,2.0,3.0) << "\n";
    std::cout << core_numeric::max_variadic(1,5,3) << "\n";

    // PUNTO 7
    std::cout << core_numeric::special_operation(2,3) << "\n";
    std::cout << core_numeric::special_operation(2.0,3.0) << "\n";
}