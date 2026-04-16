#pragma once
#include <concepts>
#include <ranges>
#include <iterator>
#include <vector>
#include <type_traits>
#include <cstddef>

namespace core_numeric{
    //==========Concepts=========
    template <typename C>
    concept Iterable = requires (C c){
    std::begin(c);
    std::end(c);
    typename C::value_type;
    };

    template <typename T>
    concept Addable = requires (T a, T b){
        {a + b}-> std::same_as<T>;
    };

    template <typename T>
    concept Divisible = requires (T a, std::size_t n){
        {a / n }-> std::same_as<T>;
    };

    //=======Concept Adicional==========
    template <typename T>
    concept Comparable = requires (T a, T b){
        {a > b} -> std::convertible_to<bool>;
    };


    //======Suma======
    template <Iterable C>
    requires Addable<typename C::value_type>
    auto sum(const C& container) {
        
        using T = typename C::value_type;
        T result{};

        for (const auto& value : container)
            result = result + value;

        return result;
    }


    //========Mean======
    template <Iterable C>
    //sum necesita a Addable
    requires Addable<typename C::value_type> &&Divisible<typename C::value_type>
    auto mean(const C& container) {
        auto total = sum(container);
        auto result = total / std::size(container);

        // Usando if constexpr
        if constexpr (std::is_integral_v<decltype(result)>) {
            return result; 
        } else {
            return result; 
        }
    }

    // =======Variance=======

    template <Iterable C>
    requires Addable<typename C::value_type>
    auto variance(const C& container) {
        using T = typename C::value_type;

        auto m = mean(container);
        T result{};

        for (const auto& x : container) {
            result = result + (x - m) * (x - m);
        }

        return result / std::size(container);
    }

    // =======Max========

    template <Iterable C>
    requires Comparable<typename C::value_type>
    auto max(const C& container) {
        auto it = std::begin(container);
        auto max_val = *it;

        for (; it != std::end(container); ++it) {
            if (*it > max_val)
                max_val = *it;
        }

        return max_val;
    }

    

    //-------Transform Reduce--------------------
    //Aplica una funcion a cada elemento del contenedor y va acumulando el resultado 
    //C tiene que ser iterable para que recorra el contenedor 
    template <Iterable C, typename Func>
    requires Addable<typename C::value_type>
    auto transform_reduce(const C& container, Func f) {

        using T = typename C::value_type;
        T result{};

    for (const auto& value : container) {
        result = result + f(value);
    }

    return result; 
    //ejm: transform_reduce(v, [](double x){ return x*x; });
    //va a calcular la suma de los cuadrado s
    }

    template <Addable T, Addable... Args>
    auto sum_variadic(T first, Args... args) {
        return (first + ... + args);
    }
    template <Addable T, Addable... Args>

    auto mean_variadic(T first, Args... args) {

        auto total = (first + ... + args);
        auto count = 1 + sizeof...(args);

    return total / count;
    }
    template <Addable T, Addable... Args>
    auto variance_variadic(T first, Args... args) {

    auto m = mean_variadic(first, args...);

    auto sq = [&](auto x) {
        return (x - m) * (x - m);
    };
    
    auto result = sq(first) + (sq(args) + ...);

    return result / (1 + sizeof...(args));
    }

    template <Comparable T, Comparable... Args>
    auto max_variadic(T first, Args... args) {

        T result = first;

        ((result = args > result ? args : result), ...);

    return result;
    }
   
    
    //------------------ otro if constexpr extra---------------
    /*
        si es entero-> suma normal
        flotante-> devuelve promedio
    
    */
    template <typename T>
    auto special_operation(T a, T b) {

        if constexpr (std::is_integral_v<T>) {
        // enteros
            return a + b;
        } else {
        // flotantes
            return (a + b) / 2;
        }
    }

} 
