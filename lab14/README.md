# Языки программирования
## Лабораторная работа 14

### Задание 1 (2)
*Напишите шаблонные функции для нахождения модуля числа `T abs(T x)`, минимума из двух чисел `T min(T x, T y)`, знака числа `int sign(T x)`. Проверьте работу каждой из функций со значениями типов `int`, `double`, `string`, `complex`. Ответьте на вопросы.*

#### Решение

Файл с программой: [01/main.cpp](01/main.cpp).

В программе шаблонные функции названы `my_abs`, `my_min` и `my_sign`, чтобы избежать конфликта имен с функциями стандартной библиотеки `std::abs` и `std::min`.

Код программы:
```cpp
#include <iostream>
#include <string>
#include <complex>

template <typename T>
T my_abs(T x) {
    return x < 0 ? -x : x;
}

template <typename T>
T my_min(T x, T y) {
    return x < y ? x : y;
}

template <typename T>
int my_sign(T x) {
    if (x > 0) return 1;
    if (x < 0) return -1;
    return 0;
}

int main() {
    int ai = -5, bi = 3;
    double ad = -2.5, bd = 1.7;
    std::string as = "apple", bs = "banana";
    std::complex<double> ac(3.0, 4.0);

    std::cout << "abs(int): " << my_abs(ai) << std::endl;
    std::cout << "abs(double): " << my_abs(ad) << std::endl;

    std::cout << "min(int): " << my_min(ai, bi) << std::endl;
    std::cout << "min(double): " << my_min(ad, bd) << std::endl;
    std::cout << "min(string): " << my_min(as, bs) << std::endl;

    std::cout << "sign(int): " << my_sign(ai) << ", " << my_sign(0) << ", " << my_sign(bi) << std::endl;
    std::cout << "sign(double): " << my_sign(ad) << ", " << my_sign(0.0) << ", " << my_sign(bd) << std::endl;

    (void)ac;
    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 1](01/screenshot.png)

#### Вывод программы

```
abs(int): 5
abs(double): 2.5
min(int): -5
min(double): -2.5
min(string): apple
sign(int): -1, 0, 1
sign(double): -1, 0, 1
```

#### Ответы на вопросы

1. **Сколько функций `abs` будет в исполняемом коде? Обоснуйте ответ.**
   В исполняемом файле будет ровно 2 функции `my_abs`: инстанцирования `my_abs<int>` и `my_abs<double>`. В C++ шаблоны функций инстанцируются лениво — компилятор генерирует машинный код только для тех конкретных типов `T`, с которыми шаблонная функция реально вызывается. Вызовы для `std::string` и `std::complex<double>` не компилируются, поэтому код для них не создается.

2. **Какие из вызовов приводят к ошибкам компиляции? Почему?**
   * `my_abs(std::string)` — для `std::string` нет оператора сравнения `<` с целым числом `0` и нет унарного минуса `-`.
   * `my_abs(std::complex<double>)` — комплексные числа не упорядочены, поэтому оператор `<` с `0` не определен.
   * `my_min(std::complex<double>, std::complex<double>)` — для `std::complex<double>` не определен оператор `<`.
   * `my_sign(std::string)` — нельзя сравнивать строку с нулем операторами `>` и `<`.
   * `my_sign(std::complex<double>)` — нельзя сравнивать комплексное число с нулем операторами `>` и `<`.

3. **Какие требования к типам предъявляет каждая из написанных функций?**
   * `my_abs(T x)`: тип `T` должен поддерживать сравнение с нулем (`x < 0`), унарный минус (`-x`) и возможность копирования/возврата по значению.
   * `my_min(T x, T y)`: тип `T` должен поддерживать бинарный оператор сравнения `<` между двумя значениями типа `T` и возврат по значению (копирование).
   * `my_sign(T x)`: тип `T` должен поддерживать сравнение с нулем с помощью операторов `>` и `<`.


### Задание 2 (2)
*Напишите шаблонную функцию `std::vector<T> filter(const std::vector<T> &V, P pred)` для создания нового вектора из значений, для которых выполняется условие, заданное callable-объектом `pred`. Проверьте работу функции на нескольких примерах.*

#### Решение

Файл с программой: [02/main.cpp](02/main.cpp).

Код программы:
```cpp
#include <iostream>
#include <vector>
#include <string>

template <typename T, typename P>
std::vector<T> filter(const std::vector<T> &V, P pred) {
    std::vector<T> res;
    for (const T &x : V) {
        if (pred(x)) {
            res.push_back(x);
        }
    }
    return res;
}

bool is_even(int x) {
    return x % 2 == 0;
}

struct GreaterThan {
    double threshold;
    bool operator()(double x) const {
        return x > threshold;
    }
};

int main() {
    std::vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8};
    auto evens = filter(nums, is_even);
    std::cout << "evens:";
    for (int x : evens) std::cout << ' ' << x;
    std::cout << std::endl;

    std::vector<double> vals = {0.5, 2.3, 4.1, 1.8, 5.9, 3.0};
    auto big = filter(vals, GreaterThan{2.5});
    std::cout << "vals > 2.5:";
    for (double x : big) std::cout << ' ' << x;
    std::cout << std::endl;

    std::vector<std::string> words = {"cat", "elephant", "dog", "giraffe", "ant"};
    auto long_words = filter(words, [](const std::string &s) { return s.size() > 3; });
    std::cout << "len > 3:";
    for (const auto &w : long_words) std::cout << ' ' << w;
    std::cout << std::endl;

    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 2](02/screenshot.png)

#### Вывод программы

```
evens: 2 4 6 8
vals > 2.5: 4.1 5.9 3
len > 3: elephant giraffe
```

#### Пояснение

Функция `filter` параметризована типом элементов `T` и типом предиката `P`. В примерах проверены три вида вызываемых объектов (callable): обычная функция (`is_even` для `int`), функтор (`GreaterThan` для `double`) и лямбда-выражение (для `std::string`).


### Задание 3 (2)
*В чем ошибка следующей программы? Можно ли ее исправить?*

```cpp
#include <iostream>
#include <tuple>
int main () {
    std::tuple<int, int, double, double> t = {1, 2, 3.5, 4.5};
    for (int i = 0; i < 4; i++) {
        std::cout << std::get<i>(t);
    }
    return 0;
}
```

#### Решение

Файл с исправленной программой: [03/main.cpp](03/main.cpp).

Код программы:
```cpp
#include <iostream>
#include <tuple>
#include <utility>

template <typename Tuple, size_t... Is>
void print_tuple_impl(const Tuple &t, std::index_sequence<Is...>) {
    ((std::cout << (Is == 0 ? "" : " ") << std::get<Is>(t)), ...);
    std::cout << std::endl;
}

template <typename... Args>
void print_tuple(const std::tuple<Args...> &t) {
    print_tuple_impl(t, std::index_sequence_for<Args...>{});
}

int main() {
    std::tuple<int, int, double, double> t = {1, 2, 3.5, 4.5};
    print_tuple(t);
    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 3](03/screenshot.png)

#### Вывод программы

```
1 2 3.5 4.5
```

#### Объяснение ошибки

Аргумент шаблона в вызове `std::get<i>(t)` обязан быть константным выражением времени компиляции (`constexpr`), так как элементы кортежа имеют разные типы и компилятор должен на этапе компиляции знать тип возвращаемого значения. Переменная цикла `i` изменяется во время выполнения и не является константой времени компиляции, поэтому код не скомпилируется.

Исправить программу можно, заменив динамический цикл обходом индексов на этапе компиляции с помощью `std::index_sequence` и выражения свертки (fold expression) из C++17, либо явным перечислением вызовов `std::get<0>(t)`, `std::get<1>(t)`, `std::get<2>(t)`, `std::get<3>(t)`.


### Задание 4 (2)
*В примере приведены четыре объявления вектора. Три допустимы начиная с C++17, два — начиная с C++11. Объясните разницу.*

```cpp
std::vector <int> v(100);
std::vector v(100);
std::vector <int> v(100, 0);
std::vector v(100, 0);
```

#### Решение

Файл с программой (проверка допустимых в C++17 объявлений): [04/main.cpp](04/main.cpp).

Код программы:
```cpp
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v1(100);
    std::vector<int> v2(100, 0);
    std::vector v3(100, 0);

    std::cout << "v1 size: " << v1.size() << ", v1[0]: " << v1[0] << std::endl;
    std::cout << "v2 size: " << v2.size() << ", v2[0]: " << v2[0] << std::endl;
    std::cout << "v3 size: " << v3.size() << ", v3[0]: " << v3[0] << std::endl;
    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 4](04/screenshot.png)

#### Объяснение каждого объявления

1. `std::vector<int> v(100);` — допустимо в C++11 и C++17 (и более ранних стандартах). Тип элемента `int` указан явно. Создается вектор из 100 нулевых элементов.
2. `std::vector v(100);` — недопустимо ни в C++11, ни в C++17. Передано только количество элементов `100`, но не указан ни сам тип, ни значение элемента, по которому его можно было бы вывести. Компилятор не может вывести параметр шаблона `T`.
3. `std::vector<int> v(100, 0);` — допустимо в C++11 и C++17. Тип элемента `int` указан явно, все 100 элементов инициализируются значением `0`.
4. `std::vector v(100, 0);` — недопустимо в C++11, но допустимо в C++17 благодаря механизму CTAD (автоматическому выводу аргументов шаблона класса). По второму аргументу `0` типа `int` компилятор выводит тип `std::vector<int>`.


### Задание 5 (3)
*Сортировка записей об автомобилях из файла `input.txt` по возрастанию цены с использованием вектора кортежей и вывод результата в `output.txt`.*

#### Решение

Файлы: [05/main.cpp](05/main.cpp), [05/input.txt](05/input.txt), [05/output.txt](05/output.txt).

Код программы:
```cpp
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <tuple>
#include <algorithm>

int main() {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");

    int n = 0;
    in >> n;
    std::string dummy;
    std::getline(in, dummy);

    std::vector<std::tuple<std::string, int, int, int>> cars;
    for (int i = 0; i < n; ++i) {
        std::string brand;
        std::getline(in, brand);
        int year = 0, mileage = 0, price = 0;
        in >> year >> mileage >> price;
        std::getline(in, dummy);
        cars.emplace_back(brand, year, mileage, price);
    }

    std::sort(cars.begin(), cars.end(), [](const auto &a, const auto &b) {
        return std::get<3>(a) < std::get<3>(b);
    });

    out << n << '\n';
    std::cout << n << std::endl;
    for (const auto &car : cars) {
        out << std::get<0>(car) << '\n'
            << std::get<1>(car) << ' ' << std::get<2>(car) << ' ' << std::get<3>(car) << '\n';
        std::cout << std::get<0>(car) << std::endl
                  << std::get<1>(car) << ' ' << std::get<2>(car) << ' ' << std::get<3>(car) << std::endl;
    }

    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 5](05/screenshot.png)

#### Вывод программы (и содержимое `output.txt`)

```
5
Kia Rio
2017 110000 950000
Lada Vesta
2021 42000 1200000
Toyota Camry
2018 85000 1850000
Mercedes E200
2020 35000 3800000
BMW X5
2019 60000 4500000
```


### Задание 6 (3)
*Напишите шаблонную функцию `auto range(const T &container)` для нахождения размаха ряда чисел в произвольном контейнере. Проверьте на `list`, `vector`, `set` с типами `int` и `double`.*

#### Решение

Файл с программой: [06/main.cpp](06/main.cpp).

Код программы:
```cpp
#include <iostream>
#include <vector>
#include <set>
#include <list>
#include <algorithm>

template <typename T>
auto range(const T &container) {
    auto [min_it, max_it] = std::minmax_element(container.begin(), container.end());
    return *max_it - *min_it;
}

int main() {
    std::vector v1 = {1, 2, 3, 4, 5};
    std::vector v2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range(v1) << ' ' << range(v2) << std::endl;
    std::set s1 = {1, 2, 3, 4, 5};
    std::set s2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range(s1) << ' ' << range(s2) << std::endl;
    std::list l1 = {1, 2, 3, 4, 5};
    std::list l2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range(l1) << ' ' << range(l2) << std::endl;
    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 6](06/screenshot.png)

#### Вывод программы

```
4 4.4
4 4.4
4 4.4
```


### Задание 7 (3)
*Сравнение двух шаблонных функций возведения в степень `ipow` (со степенью как параметром шаблона и как обычным аргументом функции).*

#### Решение

Файл с программой: [07/main.cpp](07/main.cpp).

В первую функцию добавлен заголовок `template <int N, typename T>`, который требуется для компиляции.

Код программы:
```cpp
#include <iostream>

template <int N, typename T>
constexpr __attribute__((always_inline)) T ipow(T x) {
    if constexpr (N == 1)
        return x;
    else if constexpr (N % 2 == 0)
        return ipow<N / 2>(x * x);
    else
        return ipow<N / 2>(x * x) * x;
}

template <typename T>
constexpr inline T ipow(int N, T x) {
    if (N == 1)
        return x;
    else if (N % 2 == 0)
        return ipow(N / 2, x * x);
    else
        return ipow(N / 2, x * x) * x;
}

int main() {
    constexpr int a = ipow<10>(2);
    constexpr double b = ipow<5>(1.5);
    int n = 10;
    int c = ipow(n, 2);
    double d = ipow(5, 1.5);

    std::cout << "ipow<10>(2)   = " << a << std::endl;
    std::cout << "ipow<5>(1.5)  = " << b << std::endl;
    std::cout << "ipow(10, 2)   = " << c << std::endl;
    std::cout << "ipow(5, 1.5)  = " << d << std::endl;
    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 7](07/screenshot.png)

#### Вывод программы

```
ipow<10>(2)   = 1024
ipow<5>(1.5)  = 7.59375
ipow(10, 2)   = 1024
ipow(5, 1.5)  = 7.59375
```

#### Ответы на вопросы

1. **Есть ли различия в результатах их работы?**
   При одинаковых корректных значениях `N` (натуральных числах) и `x` математический результат работы обеих функций полностью совпадает.

2. **Есть ли различия в способе выполнения?**
   * В первой функции `N` является параметром шаблона. Благодаря `if constexpr` неиспользуемые ветки полностью отбрасываются компилятором, а вызовы разворачиваются в линейную цепочку умножений (с атрибутом `always_inline`) без проверок условия и вызовов функций во время выполнения.
   * Во второй функции `N` является обычным аргументом. При вызове с известными на этапе компиляции аргументами в `constexpr`-контексте она также может быть вычислена компилятором, но при передаче runtime-переменной выполняется с проверками `if` и рекурсивными вызовами (либо встраиванием на усмотрение компилятора).

3. **Чем вторая функция лучше первой?**
   Вторая функция универсальна: в нее можно передать показатель степени `N`, неизвестный на этапе компиляции (например, введенный пользователем). Кроме того, она генерирует только одну инстанциацию функции на тип `T`, не раздувая размер бинарного кода при использовании множества разных степеней.

4. **Чем первая функция лучше второй?**
   Первая функция гарантирует разворачивание степени в оптимальную последовательность операций умножения на этапе компиляции без каких-либо проверок `N == 1` и `N % 2 == 0` во время выполнения.

5. **Являются ли эти функции рекурсивными?**
   * Вторая функция является рекурсивной (вызывает саму себя с `N / 2`).
   * Первая функция формально записана рекурсивно, но фактически на каждом шаге инстанцируется новая отдельная функция с другим параметром шаблона (`ipow<10>`, `ipow<5>`, `ipow<2>`, `ipow<1>`). Поэтому во время выполнения настоящей рекурсии нет — это рекурсия шаблонов на этапе компиляции.


### Задание 8 (3)
*Запишите шаблонный класс `numerator<T>` со статическим полем `count` и скрытыми полями `id` и `value`. Проверьте, является ли нумерация объектов разных типов сквозной.*

#### Решение

Файл с программой: [08/main.cpp](08/main.cpp).

Код программы:
```cpp
#include <iostream>
#include <vector>
#include <string>

template <typename T>
class numerator {
private:
    int id;
    T value;
public:
    static int count;

    numerator(T v) : id(count++), value(v) {}

    int getid() const {
        return id;
    }

    T getval() const {
        return value;
    }
};

template <typename T>
int numerator<T>::count = 0;

int main() {
    numerator x = 10, y = 20;
    std::cout << "x " << x.getid() << " " << x.getval() << std::endl;
    std::cout << "y " << y.getid() << " " << y.getval() << std::endl;

    std::vector<numerator<int>> v = {5, 4, 3, 2, 1};
    for (const auto &el : v) {
        std::cout << "v " << el.getid() << " " << el.getval() << std::endl;
    }

    numerator<double> d1 = 1.5, d2 = 2.5;
    std::cout << "d1 " << d1.getid() << " " << d1.getval() << std::endl;
    std::cout << "d2 " << d2.getid() << " " << d2.getval() << std::endl;

    numerator<std::string> s1 = std::string("hello"), s2 = std::string("world");
    std::cout << "s1 " << s1.getid() << " " << s1.getval() << std::endl;
    std::cout << "s2 " << s2.getid() << " " << s2.getval() << std::endl;

    std::cout << "count<int>    = " << numerator<int>::count << std::endl;
    std::cout << "count<double> = " << numerator<double>::count << std::endl;
    std::cout << "count<string> = " << numerator<std::string>::count << std::endl;
    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 8](08/screenshot.png)

#### Вывод программы

```
x 0 10
y 1 20
v 2 5
v 3 4
v 4 3
v 5 2
v 6 1
d1 0 1.5
d2 1 2.5
s1 0 hello
s2 1 world
count<int>    = 7
count<double> = 2
count<string> = 2
```

#### Объяснение результатов

Нумерация объектов разных типов **не является сквозной**. Для каждого конкретного типа `T` компилятор создает отдельный класс-специализацию (`numerator<int>`, `numerator<double>`, `numerator<std::string>`), и у каждого такого класса существует собственная независимая статическая переменная `count`. Поэтому для `int` объекты получают номера от `0` до `6` (`count<int> = 7`), а для `double` и `std::string` счетчики снова начинаются с `0`.

---

## Дополнительные задания

### Дополнительное задание 1 (5)
*Шаблонная структура `comparator<T>` со статическим методом `is_equal` и частичной специализацией для указателей с проверкой на `nullptr`.*

Файл с программой: [extra01/main.cpp](extra01/main.cpp).

Код программы:
```cpp
#include <iostream>
#include <string>

template <typename T>
struct comparator {
    static bool is_equal(const T &a, const T &b) {
        return a == b;
    }
};

template <typename T>
struct comparator<T*> {
    static bool is_equal(T *const &a, T *const &b) {
        if (a == nullptr && b == nullptr) return true;
        if (a == nullptr || b == nullptr) return false;
        return *a == *b;
    }
};

int main() {
    int a = 10, b = 10, c = 20;
    std::string s1 = "abc", s2 = "abc";
    int *p1 = &a, *p2 = &b, *p3 = &c;
    int *np1 = nullptr, *np2 = nullptr;

    std::cout << std::boolalpha;
    std::cout << "int (10, 10):        " << comparator<int>::is_equal(a, b) << std::endl;
    std::cout << "int (10, 20):        " << comparator<int>::is_equal(a, c) << std::endl;
    std::cout << "string (abc, abc):   " << comparator<std::string>::is_equal(s1, s2) << std::endl;
    std::cout << "int* (&a, &b):       " << comparator<int*>::is_equal(p1, p2) << std::endl;
    std::cout << "int* (&a, &c):       " << comparator<int*>::is_equal(p1, p3) << std::endl;
    std::cout << "int* (null, null):   " << comparator<int*>::is_equal(np1, np2) << std::endl;
    std::cout << "int* (&a, null):     " << comparator<int*>::is_equal(p1, np1) << std::endl;
    std::cout << "int* (null, &c):     " << comparator<int*>::is_equal(np1, p3) << std::endl;
    return 0;
}
```

![Скриншот работы программы extra01](extra01/screenshot.png)

### Дополнительное задание 2 (5)
*Шаблонный класс `triplex` (тройка) по аналогии с `std::pair`.*

Файл с программой: [extra02/main.cpp](extra02/main.cpp).

Код программы:
```cpp
#include <iostream>
#include <string>

template <typename T1, typename T2, typename T3>
struct triplex {
    T1 first;
    T2 second;
    T3 third;

    triplex() : first(), second(), third() {}
    triplex(const T1 &a, const T2 &b, const T3 &c) : first(a), second(b), third(c) {}

    bool operator==(const triplex &other) const {
        return first == other.first && second == other.second && third == other.third;
    }

    bool operator!=(const triplex &other) const {
        return !(*this == other);
    }

    void print() const {
        std::cout << "(" << first << ", " << second << ", " << third << ")" << std::endl;
    }
};

template <typename T1, typename T2, typename T3>
triplex<T1, T2, T3> make_triplex(const T1 &a, const T2 &b, const T3 &c) {
    return triplex<T1, T2, T3>(a, b, c);
}

int main() {
    triplex<int, double, std::string> t1(1, 2.5, "hello");
    auto t2 = make_triplex(1, 2.5, std::string("hello"));
    triplex<int, double, std::string> t3;

    t1.print();
    t2.print();
    t3.print();

    std::cout << std::boolalpha;
    std::cout << "t1 == t2: " << (t1 == t2) << std::endl;
    std::cout << "t1 == t3: " << (t1 == t3) << std::endl;
    return 0;
}
```

![Скриншот работы программы extra02](extra02/screenshot.png)

### Дополнительное задание 3 (10)
*Шаблонный класс `dictionary<Tkey, Tvalue>` с хранением в `std::vector<std::pair<Tkey, Tvalue>>` и частичной специализацией `dictionary<int, Tvalue>` с быстрым доступом по индексу ключа.*

Файл с программой: [extra03/main.cpp](extra03/main.cpp).

Код программы:
```cpp
#include <iostream>
#include <vector>
#include <utility>
#include <string>
#include <stdexcept>

template <typename Tkey, typename Tvalue>
class dictionary {
private:
    std::vector<std::pair<Tkey, Tvalue>> data;
public:
    void add(const Tkey &k, const Tvalue &v) {
        for (auto &item : data) {
            if (item.first == k) {
                item.second = v;
                return;
            }
        }
        data.emplace_back(k, v);
    }

    Tvalue &find(const Tkey &k) {
        for (auto &item : data) {
            if (item.first == k) {
                return item.second;
            }
        }
        throw std::out_of_range("Key not found");
    }

    const Tvalue &find(const Tkey &k) const {
        for (const auto &item : data) {
            if (item.first == k) {
                return item.second;
            }
        }
        throw std::out_of_range("Key not found");
    }
};

template <typename Tvalue>
class dictionary<int, Tvalue> {
private:
    std::vector<Tvalue> data;
    std::vector<bool> used;
public:
    void add(int k, const Tvalue &v) {
        if (k < 0)
            throw std::out_of_range("Negative key not allowed");
        if (static_cast<size_t>(k) >= data.size()) {
            data.resize(k + 1);
            used.resize(k + 1, false);
        }
        data[k] = v;
        used[k] = true;
    }

    Tvalue &find(int k) {
        if (k < 0 || static_cast<size_t>(k) >= data.size() || !used[k])
            throw std::out_of_range("Key not found");
        return data[k];
    }

    const Tvalue &find(int k) const {
        if (k < 0 || static_cast<size_t>(k) >= data.size() || !used[k])
            throw std::out_of_range("Key not found");
        return data[k];
    }
};

int main() {
    dictionary<std::string, int> d_str;
    d_str.add("one", 1);
    d_str.add("two", 2);
    d_str.add("three", 3);
    d_str.add("two", 22);

    std::cout << "dictionary<string, int>:" << std::endl;
    std::cout << "  one   -> " << d_str.find("one") << std::endl;
    std::cout << "  two   -> " << d_str.find("two") << std::endl;
    std::cout << "  three -> " << d_str.find("three") << std::endl;

    dictionary<int, std::string> d_int;
    d_int.add(0, "zero");
    d_int.add(5, "five");
    d_int.add(2, "two");
    d_int.add(5, "FIVE");

    std::cout << "dictionary<int, string>:" << std::endl;
    std::cout << "  0 -> " << d_int.find(0) << std::endl;
    std::cout << "  2 -> " << d_int.find(2) << std::endl;
    std::cout << "  5 -> " << d_int.find(5) << std::endl;

    return 0;
}
```

![Скриншот работы программы extra03](extra03/screenshot.png)
