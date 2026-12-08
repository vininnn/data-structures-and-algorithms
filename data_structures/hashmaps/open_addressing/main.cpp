#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

#include "open_addressing_hashmap.hpp"

static void section(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

int main() {
    // ---------------------------------------------------------------
    // 1. int -> int (linear probing): 12 pares, chave = n, valor = n^2
    // ---------------------------------------------------------------
    section("int -> int (linear)");

    LinearProbingHashMap<int, int> squares;

    for (int i = 1; i <= 12; ++i) {
        squares.insert(i, i * i);
    }

    std::cout << squares << '\n';
    std::cout << "size = " << squares.get_size() << ", load factor = " << squares.load_factor() << '\n';
    assert(squares.get_size() == 12);
    assert(squares.get(7) == 49);
    assert(squares.contains_key(12));
    assert(!squares.contains_key(13));
    assert(squares.contains_value(144));
    assert(!squares.contains_value(50));

    // insert numa chave existente atualiza, sem aumentar o tamanho
    squares.insert(3, 999);
    assert(squares.get(3) == 999);
    assert(squares.get_size() == 12);
    
    // operator[]: cria se nao existe, referencia se existe
    squares[5] = 500;
    squares[20] = 400;
    std::cout << "apos squares[5] = 500 e squares[20] = 400: " << squares << '\n';
    assert(squares.get(5) == 500);
    assert(squares.get_size() == 13);
    std::cout << "size = " << squares.get_size() << ", load factor = " << squares.load_factor() << '\n';

    // replace so mexe em chave existente
    assert(squares.replace(1, 111));
    assert(!squares.replace(1000, 1));
    assert(squares.get(1) == 111);

    // remove: deixa tombstone, e a busca das outras chaves continua funcionando
    assert(squares.remove(4));
    assert(!squares.remove(4));
    assert(!squares.contains_key(4));
    assert(squares.get_size() == 12);
    for (int i = 6; i <= 12; ++i) {
        assert(squares.contains_key(i));
    }
    std::cout << "apos remove(4): " << squares << '\n';

    // get de chave inexistente lanca excecao
    try {
        squares.get(4);
        assert(false);
    } catch (const std::out_of_range& e) {
        std::cout << "get(4) lancou: " << e.what() << '\n';
    }

    // ---------------------------------------------------------------
    // 2. string -> int: estoque de uma mercearia (12 itens)
    // ---------------------------------------------------------------
    section("string -> int (estoque)");

    LinearProbingHashMap<std::string, int> stock;

    stock.insert("arroz", 40);
    stock.insert("feijao", 35);
    stock.insert("macarrao", 28);
    stock.insert("farinha", 22);
    stock.insert("acucar", 50);
    stock.insert("sal", 60);
    stock.insert("cafe", 18);
    stock.insert("leite", 75);
    stock.insert("oleo", 30);
    stock.insert("ovos", 120);
    stock.insert("manteiga", 15);
    stock.insert("bolacha", 45);

    std::cout << stock << '\n';
    assert(stock.get_size() == 12);
    assert(stock.get("leite") == 75);

    stock["cafe"] += 10;       // operator[] devolve referencia, entao += funciona
    stock["chocolate"] = 25;   // chave nova
    stock.remove("sal");
    assert(stock.get("cafe") == 28);
    assert(stock.contains_key("chocolate"));
    assert(!stock.contains_key("sal"));
    std::cout << "apos ajustes: " << stock << '\n';
    std::cout << "size = " << stock.get_size()
              << ", load factor = " << stock.load_factor() << '\n';

    // ---------------------------------------------------------------
    // 3. string -> string: paises e capitais (12 pares)
    // ---------------------------------------------------------------
    section("string -> string (capitais)");

    LinearProbingHashMap<std::string, std::string> capitals;

    capitals.insert("Brasil", "Brasilia");
    capitals.insert("Argentina", "Buenos Aires");
    capitals.insert("Chile", "Santiago");
    capitals.insert("Uruguai", "Montevideu");
    capitals.insert("Paraguai", "Assuncao");
    capitals.insert("Peru", "Lima");
    capitals.insert("Colombia", "Bogota");
    capitals.insert("Franca", "Paris");
    capitals.insert("Italia", "Roma");
    capitals.insert("Japao", "Toquio");
    capitals.insert("Egito", "Cairo");
    capitals.insert("Canada", "Ottawa");

    std::cout << capitals << '\n';
    assert(capitals.get_size() == 12);
    assert(capitals.get("Japao") == "Toquio");
    assert(capitals.contains_value("Lima"));

    // ---------------------------------------------------------------
    // 4. Construtor por lista e operator= por lista
    // ---------------------------------------------------------------
    // section("lista de inicializacao");

    // LinearProbingHashMap<std::string, int> ages = {
    //     {"Ana", 21}, {"Bruno", 34}, {"Carla", 29}, {"Diego", 45},
    //     {"Elisa", 52}, {"Fabio", 38}, {"Gabi", 19}, {"Heitor", 61},
    //     {"Iris", 27}, {"Joao", 33}, {"Karen", 41}, {"Lucas", 24}
    // };

    // std::cout << ages << '\n';
    // assert(ages.get_size() == 12);
    // assert(ages.get("Heitor") == 61);

    // ages = {{"Mia", 30}, {"Nina", 22}, {"Mia", 31}};  // chave repetida: vale a ultima
    // std::cout << "apos operator= : " << ages << '\n';
    // assert(ages.get_size() == 2);
    // assert(ages.get("Mia") == 31);
    // assert(!ages.contains_key("Ana"));

    // ---------------------------------------------------------------
    // 5. Quadratic probing com colisoes forcadas
    // ---------------------------------------------------------------
    section("int -> int (quadratic, colisoes forcadas)");

    // std::hash<int> costuma ser a identidade, entao multiplos de 16 caem
    // todos no slot 0 de uma tabela de 16 e dependem da sondagem
    QuadraticProbingHashMap<int, int> quad(16);

    for (int i = 0; i < 12; ++i) {
        quad.insert(i * 16, i);
    }

    std::cout << quad << '\n';
    assert(quad.get_size() == 12);
    for (int i = 0; i < 12; ++i) {
        assert(quad.get(i * 16) == i);
    }

    // ---------------------------------------------------------------
    // 6. Estresse de tombstones: muito insert/remove, quase nada vivo
    // ---------------------------------------------------------------
    section("estresse de tombstones");

    LinearProbingHashMap<int, int> churn;

    for (int i = 0; i < 100000; ++i) {
        churn.insert(i, i);
        churn.remove(i);
    }

    std::cout << "size = " << churn.get_size()
              << ", load factor = " << churn.load_factor() << '\n';
    assert(churn.get_size() == 0);
    assert(churn.load_factor() <= churn.max_load_factor());

    // ---------------------------------------------------------------
    // 7. clear
    // ---------------------------------------------------------------
    section("clear");

    stock.clear();
    std::cout << "stock apos clear: " << stock << ", empty = " << std::boolalpha << stock.empty() << '\n';
    assert(stock.empty());

    std::cout << "\nTodos os testes passaram.\n";
    return 0;
}