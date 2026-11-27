#include <iostream>
#include <vector>

// Retorna o índice (começando em 1) do inimigo que deve ser removido
// para equilibrar os times, ou -1 se não for possível ou necessário.
int FindEnemyToRemove(const std::vector<int>& enemies) {
    int N = enemies.size();

    long long totalOdd = 0, totalEven = 0;

    // Calcular a soma total dos inimigos em posições ímpares e pares
    for (int i = 1; i <= N; i++) {
        if (i % 2 == 1) totalOdd += enemies[i - 1];
        else totalEven += enemies[i - 1];
    }

    // Se os times já estão equilibrados, retorne -1.
    if (totalOdd == totalEven) return -1;

    long long oddBefore = 0, evenBefore = 0;

    for (int i = 1; i <= N; i++) {
        long long x = enemies[i - 1];

        long long oddAfter, evenAfter;

        // Calcular a soma dos inimigos restantes após a remoção do inimigo i
        // Se ímpar, removemos de odd
        if (i % 2 == 1) { 
            oddAfter = totalOdd - oddBefore - x;
            evenAfter = totalEven - evenBefore;  
        } 
        // Se par, removemos de even
        else { 
            oddAfter = totalOdd - oddBefore;
            evenAfter = totalEven - evenBefore - x;
        }

        long long newOdd = oddBefore + evenAfter;
        long long newEven = evenBefore + oddAfter;

        // Se a nova diferença for zero, encontramos o inimigo a ser removido
        if (newOdd == newEven) {
            return i;
        }

        // Caso contrário, atualizar os anteriores e continuar o loop
        if (i % 2 == 1) oddBefore += x;
        else evenBefore += x;
    }

    return -1;
}

struct TestCase
{
    std::vector<int> enemies;
    int expected;
};

int main()
{
    std::vector<TestCase> tests = {
        { {2, 4, 6, 3, 4}, 4 },  // Exemplo do enunciado
        { {1, 2}, -1 },          // Nenhuma remoção equilibra os times
        {std::vector<int>(200000, 1), -1}, // Caso de teste com 200000 inimigos, todos iguais
        {std::vector<int>(199999, 1), 1}, // Caso de teste com 199999 inimigos, todos iguais
    };

    // Caso de teste com 200000 inimigos alternando entre 1 e 2, começando com 1
    std::vector<int> test_case_alternate_2_1(200000);
    for (int i = 0; i < 200000; i++) {
        test_case_alternate_2_1[i] = (i % 2 == 0) ? 1 : 2;
    }
    tests.push_back({test_case_alternate_2_1, 100002}); 

    // Caso de teste com 200000 inimigos alternando entre 1 e 2, começando com 2
    std::vector<int> test_case_alternate_1_2(200000);
    for (int i = 0; i < 200000; i++) {
        test_case_alternate_1_2[i] = (i % 2 == 0) ? 2 : 1;
    }
    tests.push_back({test_case_alternate_1_2, 99999}); 

    int passed = 0;
    for (size_t t = 0; t < tests.size(); ++t)
    {
        int result = FindEnemyToRemove(tests[t].enemies);
        bool ok = (result == tests[t].expected);
        if (ok)
            ++passed;

        std::cout << "Teste " << (t + 1) << ": "
                  << (ok ? "OK" : "FALHOU")
                  << " (esperado " << tests[t].expected
                  << ", obtido " << result << ")\n";
    }

    std::cout << passed << "/" << tests.size() << " testes passaram.\n";
    return 0;
}
