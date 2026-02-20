# Timemanager

**Zdrojový kód:** https://gitlab.fel.cvut.cz/loktiyur/timemanagement  
**Použitý commit:** 583932eecf6459b3c17d6045a429ffc2a41be414

## Vstup

Cílem dané práce je implementace a porovnání výkonu dvou algoritmů: Greedy a Dynamic Programming. Porovnání proběhne v rámci aplikace pro výběr úloh s omezeným časem tak, aby byla maximalizována jejich celková důležitost (importance). Program umožňuje porovnání obou algoritmů z hlediska kvality řešení a doby běhu.

## Použité algoritmy

Pro implementaci daného programu byly napsány dva algoritmy: Greedy a Dynamic Programming.

## Greedy algoritmus

Hladový algoritmus je jedním z možných způsobů řešení optimalizačních úloh v matematice a informatice. V každém svém kroku vybírá lokálně nejlepší řešení, přičemž existuje šance, že takto nalezne minimum globální [1].

Algoritmus je implementován jako funkce typu `std::vector<task>`, která přijímá dva parametry: vector úloh typu `std::vector<task>` a dostupný čas typu `int`. Funkce vrací vector úloh, který obsahuje pouze úlohy s nejvyšší důležitostí, které lze udělat za dostupný čas.

V daném programu Greedy algoritmus funguje tak, že na začátku seřadí všechny struktury Task podle poměru efektivity (efektivita = importance / time) a pak vezme nejvýhodnější možné úkoly dokud není vyčerpán dostupný čas.

### Seřazení úloh

Seřazení probíhá pomocí algoritmu Bubble Sort. Algoritmus Bubble Sort porovnává sousední úlohy a prohodí je mezi sebou pokud platí podmínka, že následující úloha má vyšší efektivitu.

```cpp
for (int i = 0; i < tasks.size()-1; i++) {
    for (int j = 0; j < tasks.size()-i-1; j++) {
        float efficiency1 = float(tasks[j].importance) / float(tasks[j].duration);
        float efficiency2 = float(tasks[j+1].importance) / float(tasks[j+1].duration);
        if (efficiency2 > efficiency1) {
            std::swap(tasks[j], tasks[j+1]); // swap tasks
        }
    }
}
```

### Výběr úloh

Poté algoritmus prochází seřazený vektor úloh a vybírá úlohu a vkládá ji do výsledného vektoru pokud čas její výkonu je menší než dostupný čas a dostupný čas nerovná se nule (během přidání se také odečítá čas výkonu úlohy od dostupného času). Pokud se dostupný čas rovná nule, algoritmus se zastaví a výsledný vektor je dokončen.

```cpp
int time = available_time;
std::vector<task> greedy_tasks;

// select tasks while there is time
for (auto &t: tasks) {
    if (time == 0) break;
    if (time >= t.duration) {
        greedy_tasks.push_back(t);
        time -= t.duration;
    }
}

return greedy_tasks;
```

## Dynamic Programming

Dynamické programování je metoda pro efektivní řešení určitých optimalizačních úloh. Lze jej použít pro řešení úloh, které lze rozdělit na podúlohy, jejichž optimální řešení lze použít při řešení původní úlohy. Princip dynamického programování spočívá v rekurzivním dělení úlohy na menší části, které se řeší ve vhodném pořadí, jejich výsledky se zaznamenávají a jsou použity pro řešení složitějších podúloh včetně původní úlohy [2].

Algoritmus je implementován jako funkce typu `std::vector<task>`, která stejně jako předchozí funkce přijímá stejné parametry `std::vector<task> tasks` a `int available_time` a vrací také vektor nejproduktivnějších úloh pro výkon za dostupný čas.

V daném programu je algoritmus dynamického programování použit pro nalezení optimální kombinace úloh, která maximalizuje celkovou hodnotu importance při omezeném dostupném čase.

Algoritmus pracuje na principu **0/1 batohu (Knapsack problem)**, kde každá úloha může být buď vybrána, nebo nevybrána.

### Vytvoření tabulky

Na začátku se vytvoří dvourozměrné pole `dp`, kde `i` představuje počet zvažovaných úloh a `j` představuje dostupný čas.

Hodnota `dp[i][j]` udává maximální importance, kterou lze dosáhnout pomocí prvních `i` úloh při čase `j`.

```cpp
std::vector<std::vector<int>> dp(
    n + 1,
    std::vector<int>(available_time + 1, 0)
);
```

### Vyplnění tabulky

Poté se tabulka postupně vyplňuje. Pro každou úlohu algoritmus porovnává dvě možnosti: úloha se vybere (pokud to dovolí dostupný čas) nebo úloha se nevybere. Vybere se varianta s vyšší výslednou hodnotou importance.

```cpp
for (int i = 1; i <= n; i++) {
    int importance = tasks[i - 1].importance;
    int duration = tasks[i - 1].duration;

    for (int j = 0; j <= available_time; j++) {
        dp[i][j] = dp[i - 1][j];

        if (j >= duration) {
            dp[i][j] = std::max(
                dp[i][j],
                dp[i - 1][j - duration] + importance
            );
        }
    }
}
```

### Rekonstrukce řešení

Po vyplnění celé tabulky algoritmus přechází k rekonstrukci řešení.

Začíná se od poslední úlohy a kontroluje se, zda byla daná úloha do řešení zahrnuta.

Pokud se hodnota v aktuální buňce liší od hodnoty v buňce nad ní, znamená to, že daná úloha byla zahrnuta do optimálního řešení.

V takovém případě se úloha přidá do výsledného vektoru a čas se odečte.

Tento proces se opakuje pro všechny úlohy, dokud není zrekonstruováno celé optimální řešení.

## Měření výkonu

Měření výkonu algoritmů je implementováno v hlavní funkci `main()`, kde se oba algoritmy spouštějí a měří se jejich doba běhu. Program pak vypíše výsledky obou algoritmů včetně jejich doby běhu.

Aby výsledky byly přesnější, každý režim se spustí tisíckrát, čas výkonu se přičítá a pak se dělí na 1000. Výstupem každého režimu je název režimu, výstup `print_result` pro daný režim a průměrná doba běhu (`average_execution time`) pro daný režim.

```cpp
int available_time = 8;
const int runs = 1000;

// GREEDY
long long greedy_total_us = 0;
std::vector<task> greedy_result;

for (int i = 0; i < runs; ++i) {
    auto start = clock::now();
    greedy_result = greedy(tasks, available_time);
    auto end = clock::now();

    greedy_total_us +=
        std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
}

double greedy_avg_ms =
    static_cast<double>(greedy_total_us) / runs / 1000.0;

std::cout << "Greedy result:\n";
print_result(greedy_result);
std::cout << std::fixed << std::setprecision(3);
std::cout << "Average execution time: " << greedy_avg_ms << " ms\n\n";
```

## Test_mass

Hromadné testování algoritmů je v programu řešeno pomocí funkce `test_mass_generated`, která slouží k porovnání Greedy algoritmu a algoritmu dynamického programování na více automaticky vygenerovaných vstupech. Vstupní soubory `test1.txt` až `test7.txt` se nachází ve složce `data` a obsahují různý počet úloh. Funkce postupně načítá úlohy ze souborů pomocí funkce `load_tasks` a pro každý soubor spouští oba algoritmy nad stejnými daty a se stejným dostupným časem.

```cpp
auto greedy_result = scheduler.solveGreedy(tasks, available_time);
auto dp_result = scheduler.solveDP(tasks, available_time);
```

Doba běhu algoritmů je měřena pomocí knihovny `<chrono>`, kdy se zaznamená čas před a po spuštění algoritmu a rozdíl se převede na milisekundy.

```cpp
auto greedy_ms =
    std::chrono::duration_cast<std::chrono::microseconds>
    (end_g - start_g).count() / 1000.0;
```

Po dokončení výpočtů program vypíše základní statistiky, konkrétně počet úloh na vstupu, počet vybraných úloh, celkovou hodnotu importance a dobu běhu algoritmu.

```cpp
std::cout << "Total tasks in file: " << tasks.size() << "\n";
```

## Porovnání algoritmů

| Vstup | Greedy – importance | DP – importance | Greedy čas | DP čas |
|-------|---------------------|-----------------|------------|--------|
| Small | 5 | 5 | 0.001 ms | 0.001 ms |
| Medium | 5 | 5 | 0.015 ms | 0.007 ms |
| Large | 6 | 6 | 0.951 ms | 0.067 ms |
| mass_test1 (15 řádků) | 7 | 8 | 0.003 ms | 0.006 ms |
| mass_test4 (300 řádků) | 16 | 16 | 0.637 ms | 0.023 ms |
| mass_test6 (850 řádků) | 17 | 17 | 4.902 ms | 0.087 ms |
| mass_test7 (1000 řádků) | 16 | 16 | 6.364 ms | 0.068 ms |

### Výsledky měření

Při praktickém testování na dodaných i generovaných vstupech bylo pozorováno, že v této implementaci měl Greedy algoritmus výrazně delší dobu běhu než algoritmus dynamického programování, zejména u větších vstupních souborů.

Tento rozdíl je způsoben použitím algoritmu **Bubble Sort** pro řazení úloh v Greedy algoritmu, jehož časová složitost je $O(n^{2})$. Naproti tomu algoritmus dynamického programování pracuje se složitostí $O(n \cdot T)$, kde $T$ představuje dostupný čas, který byl v testech relativně malý.

Z hlediska kvality řešení dosahovaly oba algoritmy ve většině případů stejné hodnoty importance, přičemž v některých případech algoritmus dynamického programování nalezl lepší řešení. Na základě těchto výsledků lze říci, že algoritmus dynamického programování byl v této implementaci efektivnější jak z hlediska doby běhu, tak i kvality řešení.

## Použité zdroje

**[1]** - Hladový algoritmus  
Použito pro napsání dokumentace  
https://cs.wikipedia.org/wiki/Hladov%C3%BD_algoritmus

**[2]** - Dynamické programování  
Použito pro napsání dokumentace  
https://cs.wikipedia.org/wiki/Dynamick%C3%A9_programov%C3%A1n%C3%AD

**[3]** - GeeksforGeeks – 0/1 Knapsack Problem (Dynamic Programming)  
Použito jako inspirační zdroj pro implementaci dynamického programování.  
https://www.geeksforgeeks.org/0-1-knapsack-problem-dp-10/