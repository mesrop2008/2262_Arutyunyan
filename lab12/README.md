# Языки программирования
## Лабораторная работа 12

### Задание 1 (2)
*Запишите класс box с тремя скрытыми полями типа с плавающей точкой: length, widht, height. Добавьте в класс инициализирующий конструктор. Найдите размер одного объекта этого класса с использованием sizeof.*

#### Решение

Файл с программой: [01/main.cpp](01/main.cpp).

Код программы:
```cpp
#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}
};

int main() {
    box b(2.0, 3.0, 4.0);
    std::cout << "sizeof(box) = " << sizeof(box) << std::endl;
    std::cout << "sizeof(b) = " << sizeof(b) << std::endl;
    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 1](01/screenshot.png)

#### Вывод программы

```
sizeof(box) = 24
sizeof(b) = 24
```

#### Объяснение

Класс `box` содержит три поля типа `double`, размер каждого из которых на используемой архитектуре составляет 8 байт. Инициализирующий конструктор размещается в сегменте кода и не занимает места в экземпляре объекта. Суммарный размер одного объекта составляет `3 * 8 = 24` байта.


### Задание 2 (2)
*Добавьте в класс методы для вычисления объема коробки и площади поверхности всех граней. Напишите программу, тестирующую работу методов. Проверьте, изменился ли размер одного объекта этого класса. Объясните результат.*

#### Решение

Файл с программой: [02/main.cpp](02/main.cpp).

Код программы:
```cpp
#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}

    double volume() {
        return length * widht * height;
    }

    double surface_area() {
        return 2.0 * (length * widht + length * height + widht * height);
    }
};

int main() {
    box b(2.0, 3.0, 4.0);
    std::cout << "volume = " << b.volume() << std::endl;
    std::cout << "surface_area = " << b.surface_area() << std::endl;
    std::cout << "sizeof(b) = " << sizeof(b) << std::endl;
    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 2](02/screenshot.png)

#### Вывод программы

```
volume = 24
surface_area = 52
sizeof(b) = 24
```

#### Объяснение

Размер объекта не изменился и остался равен 24 байтам. Обычные невиртуальные методы класса в C++ компилируются в единый экземпляр машинного кода в текстовом сегменте программы и не хранятся внутри каждого отдельного объекта. При вызове метода ему неявно передается указатель `this` на конкретный объект, поэтому добавление методов `volume` и `surface_area` никак не увеличивает размер экземпляров класса в памяти.


### Задание 3 (2)
*Создайте два объекта x и y класса box в куче. Напишите программу, для проверки работы методов, которая будет использовать оба объекта. Не забывайте, что объекты созданные в куче следует освобождать.*
*В отчет запишите отличия программы на С++ от аналогичной программы на Java.*

#### Решение

Файл с программой: [03/main.cpp](03/main.cpp).

Код программы:
```cpp
#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}

    double volume() {
        return length * widht * height;
    }

    double surface_area() {
        return 2.0 * (length * widht + length * height + widht * height);
    }
};

int main() {
    box *x = new box(2.0, 3.0, 4.0);
    box *y = new box(5.0, 6.0, 7.0);

    std::cout << "x: volume = " << x->volume() << ", surface_area = " << x->surface_area() << std::endl;
    std::cout << "y: volume = " << y->volume() << ", surface_area = " << y->surface_area() << std::endl;

    delete x;
    delete y;
    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 3](03/screenshot.png)

#### Вывод программы

```
x: volume = 24, surface_area = 52
y: volume = 210, surface_area = 214
```

#### Отличия программы на C++ от аналогичной программы на Java

1. **Управление памятью**: в C++ объекты, созданные в куче оператором `new`, программист обязан освобождать вручную с помощью оператора `delete` (иначе возникает утечка памяти). В Java освобождением неиспользуемых объектов автоматически занимается сборщик мусора (Garbage Collector), а оператора `delete` нет.
2. **Указатели и ссылки**: в C++ оператор `new` возвращает указатель (`box *`), и для обращения к методам объекта по указателю используется оператор стрелка `->` (например, `x->volume()`). В Java переменная объектного типа является управляемой ссылкой, и методы вызываются через точку `x.volume()`.
3. **Место размещения объектов**: в C++ программист сам выбирает, где создавать объект — на стеке (`box b(...);`), в статической памяти или в куче (`new box(...)`). В Java все экземпляры классов всегда создаются исключительно в куче.
4. **Структура программы**: в C++ функции и точка входа `main` могут располагаться вне классов, тогда как в Java весь исполняемый код (включая метод `main`) обязан находиться внутри какого-либо класса.


### Задание 4 (2)
*Добавьте в класс одно статическое поле и метод для вывода адресов всех четырех полей. Создайте три объекта этого класса в куче, в статической памяти и на стеке. Выведите адреса полей. Объясните результат.*

#### Решение

Файл с программой: [04/main.cpp](04/main.cpp).

Код программы:
```cpp
#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
    static int count;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {
        count++;
    }

    void print_addresses(const char *name) {
        std::cout << name << ":" << std::endl;
        std::cout << "  &length = " << &length << std::endl;
        std::cout << "  &widht  = " << &widht << std::endl;
        std::cout << "  &height = " << &height << std::endl;
        std::cout << "  &count  = " << &count << std::endl;
    }
};

int box::count = 0;

int main() {
    box *heap_obj = new box(1.0, 2.0, 3.0);
    static box static_obj(4.0, 5.0, 6.0);
    box stack_obj(7.0, 8.0, 9.0);

    heap_obj->print_addresses("heap_obj");
    static_obj.print_addresses("static_obj");
    stack_obj.print_addresses("stack_obj");

    delete heap_obj;
    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 4](04/screenshot.png)

#### Вывод программы

```
heap_obj:
  &length = 0x8dca28
  &widht  = 0x8dca30
  &height = 0x8dca38
  &count  = 0x406040
static_obj:
  &length = 0x406048
  &widht  = 0x406050
  &height = 0x406058
  &count  = 0x406040
stack_obj:
  &length = 0x61fec0
  &widht  = 0x61fec8
  &height = 0x61fed0
  &count  = 0x406040
```

#### Объяснение результата

1. Поля экземпляра (`length`, `widht`, `height`) у каждого из трех объектов имеют собственные уникальные адреса и идут внутри объекта подряд с шагом 8 байт (размер `double`):
   * у `heap_obj` они лежат в области динамической памяти (куче, `0x8dca28` .. `0x8dca38`);
   * у `static_obj` они находятся в сегменте статических данных (`0x406048` .. `0x406058`);
   * у `stack_obj` они располагаются на стеке (`0x61fec0` .. `0x61fed0`).
2. Статическое поле `count` имеет абсолютно одинаковый адрес `0x406040` при обращении через любой из трех объектов, и этот адрес находится в статической области памяти (рядом с `static_obj`). Это объясняется тем, что статическое поле принадлежит классу в целом, а не конкретному экземпляру: оно создается в единственном экземпляре на всю программу и разделяется всеми объектами класса.


### Задание 5 (2)
*Напишите программу, которая продемонстрирует разницу между присваиванием x=y и \*x=\*y.*

#### Решение

Файл с программой: [05/main.cpp](05/main.cpp).

Код программы:
```cpp
#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}

    void set_length(double l) {
        length = l;
    }

    double volume() {
        return length * widht * height;
    }
};

int main() {
    box *x = new box(1.0, 2.0, 3.0);
    box *y = new box(4.0, 5.0, 6.0);
    std::cout << "Initial: x=" << x << " vol=" << x->volume()
              << ", y=" << y << " vol=" << y->volume() << std::endl;

    *x = *y;
    std::cout << "After *x = *y: x=" << x << " vol=" << x->volume()
              << ", y=" << y << " vol=" << y->volume() << std::endl;

    y->set_length(10.0);
    std::cout << "After y->set_length(10): x vol=" << x->volume()
              << ", y vol=" << y->volume() << std::endl;

    box *old_x = x;
    x = y;
    std::cout << "After x = y: x=" << x << " vol=" << x->volume()
              << ", y=" << y << " vol=" << y->volume() << std::endl;

    y->set_length(20.0);
    std::cout << "After y->set_length(20): x vol=" << x->volume()
              << ", y vol=" << y->volume() << std::endl;

    delete old_x;
    delete y;
    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 5](05/screenshot.png)

#### Вывод программы

```
Initial: x=0x649f30 vol=6, y=0x64a030 vol=120
After *x = *y: x=0x649f30 vol=120, y=0x64a030 vol=120
After y->set_length(10): x vol=120, y vol=300
After x = y: x=0x64a030 vol=300, y=0x64a030 vol=300
After y->set_length(20): x vol=600, y vol=600
```

#### Объяснение различий

1. При выполнении `*x = *y;` происходит поэлементное копирование значений полей объекта по адресу `y` в объект по адресу `x`. Сами указатели `x` и `y` по-прежнему указывают на два разных независимых объекта в памяти (`0x649f30` и `0x64a030`), поэтому дальнейшее изменение `*y` (`set_length(10)`) не отражается на `*x`.
2. При выполнении `x = y;` копируется только адрес из указателя `y` в указатель `x`. После этого оба указателя ссылаются на один и тот же объект в памяти (`0x64a030`), а любые изменения через `y` (`set_length(20)`) сразу видны и через `x`. Если не сохранить старый адрес `x` до присваивания, исходный объект `0x649f30` окажется потерянным в памяти (утечка памяти).


### Задание 6 (3)
*Запишите класс rational (рациональное число, представленное в виде дроби).*

```cpp
class rational {
private :
    long long nom;
    unsigned long long denom;
};
```

*Добавьте в класс конструкторы так, чтобы:*
* *по умолчанию дробь инициализировалась как 0/1;*
* *работала инициализация `rational r = 3`;*
* *работала инициализация `rational r(-2, 3)`;*
* *работала инициализация `rational t = r`;*

#### Решение

Файл с программой: [06/main.cpp](06/main.cpp).

Код программы:
```cpp
#include <iostream>

class rational {
private:
    long long nom;
    unsigned long long denom;
public:
    rational() : nom(0), denom(1) {}
    rational(long long n) : nom(n), denom(1) {}
    rational(long long n, unsigned long long d) : nom(n), denom(d == 0 ? 1 : d) {}
    rational(const rational &other) : nom(other.nom), denom(other.denom) {}

    void print() const {
        std::cout << nom << "/" << denom << std::endl;
    }
};

int main() {
    rational a;
    rational r = 3;
    rational q(-2, 3);
    rational t = q;

    std::cout << "a: ";
    a.print();
    std::cout << "r: ";
    r.print();
    std::cout << "q: ";
    q.print();
    std::cout << "t: ";
    t.print();
    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы 6](06/screenshot.png)

#### Вывод программы

```
a: 0/1
r: 3/1
q: -2/3
t: -2/3
```

#### Объяснение

В класс добавлены четыре конструктора:
1. Конструктор по умолчанию `rational()` инициализирует поля `nom = 0` и `denom = 1`.
2. Преобразующий конструктор `rational(long long n)` без ключевого слова `explicit` позволяет выполнять неявное преобразование целого числа при инициализации вида `rational r = 3;`, задавая `nom = 3` и `denom = 1`.
3. Конструктор с двумя параметрами `rational(long long n, unsigned long long d)` обеспечивает инициализацию `rational q(-2, 3);` с защитой от нулевого знаменателя.
4. Конструктор копирования `rational(const rational &other)` копирует поля `nom` и `denom` при инициализации `rational t = q;`.


### Задание 7 (2)
*Напишите программу на Python в которой будет определяться класс Point с двумя полями x и y. Класс должен содержать конструктор и метод str для создания текстового представления точки.*
*Напишите программу для проверки работы методов.*
*Выведите словарь полей объекта и ссылку на класс объекта, используя dict и class.*
*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

#### Решение

Файл с программой: [07/main.py](07/main.py).

Код программы:
```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"Point({self.x}, {self.y})"


p = Point(3, 4)
print(p)
print("__dict__:", p.__dict__)
print("__class__:", p.__class__)
```

#### Скриншот работы программы

![Скриншот работы программы 7](07/screenshot.png)

#### Вывод программы

```
Point(3, 4)
__dict__: {'x': 3, 'y': 4}
__class__: <class '__main__.Point'>
```

#### Особенности объектной модели Python

1. **Хранение полей экземпляра в словаре `__dict__`**: в отличие от C++, где поля класса имеют фиксированное смещение в памяти, в Python атрибуты конкретного экземпляра хранятся динамически в хеш-таблице (словаре) `p.__dict__`. Благодаря этому атрибуты можно добавлять, изменять и удалять во время выполнения программы.
2. **Класс как объект времени выполнения**: сам класс `Point` является объектом в памяти. Каждый экземпляр хранит ссылку на свой класс в специальном атрибуте `__class__`.
3. **Разделение данных и методов**: в `__dict__` экземпляра хранятся только его данные (`x` и `y`), а методы (такие как `__init__` и `__str__`) хранятся в словаре самого класса `Point.__dict__` и находятся через ссылку `__class__`.


### Задание 8 (2)
*Напишите программу на Python в которой будет определяться класс Rectangle с двумя полями типа Point. Точки задают левый верхний и правый нижний угол прямоугольника. Класс должен содержать конструктор и метод str для создания текстового представления прямоугольника.*
*Напишите программу для проверки работы методов.*

#### Решение

Файл с программой: [08/main.py](08/main.py).

Код программы:
```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"Point({self.x}, {self.y})"


class Rectangle:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return f"Rectangle({self.p1}, {self.p2})"


rect = Rectangle(Point(1, 5), Point(6, 2))
print(rect)
```

#### Скриншот работы программы

![Скриншот работы программы 8](08/screenshot.png)

#### Вывод программы

```
Rectangle(Point(1, 5), Point(6, 2))
```


### Задание 9 (2)
*Добавьте в класс функцию для вычисления площади прямоугольника. Функцию следует добавить не в момент определения класса, а в процессе работы программы.*
*Проверьте работоспособность функции.*
*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

#### Решение

Файл с программой: [09/main.py](09/main.py).

Код программы:
```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"Point({self.x}, {self.y})"


class Rectangle:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return f"Rectangle({self.p1}, {self.p2})"


def area(self):
    width = abs(self.p2.x - self.p1.x)
    height = abs(self.p1.y - self.p2.y)
    return width * height


rect = Rectangle(Point(1, 5), Point(6, 2))
Rectangle.area = area
print(rect)
print("area:", rect.area())
```

#### Скриншот работы программы

![Скриншот работы программы 9](09/screenshot.png)

#### Вывод программы

```
Rectangle(Point(1, 5), Point(6, 2))
area: 15
```

#### Особенности объектной модели Python

1. **Изменяемость классов во время выполнения**: класс в Python не замораживается после завершения описания `class Rectangle:`. Это динамический объект, к пространству имен которого можно в любой момент привязать новую функцию (`Rectangle.area = area`).
2. **Позднее связывание и механизм поиска атрибутов**: при обращении `rect.area()` интерпретатор не находит `area` в `rect.__dict__` и обращается к классу через `rect.__class__`. Поскольку объект `rect` был создан еще до добавления метода `area`, он все равно получает доступ к новому методу.
3. **Функции как методы**: любая обычная функция с первым параметром `self`, присвоенная атрибуту класса, автоматически работает как связанный метод (bound method) для всех экземпляров этого класса, получая сам объект в качестве первого аргумента.


### Задание 10 (2)
*Добавьте в программу класс Segment с двумя полями типа Point. Точки задают концы отрезка. Класс должен содержать конструктор, метод str для создания текстового представления отрезка и метод length для нахождения длины отрезка.*
*Напишите программу для проверки работы методов.*
*Измените тип ранее созданного объекта класса Rectangle на Segment. Объект должен создаваться с типом Rectangle, а после изменить тип на Segment.*
*Проверьте работу методов до и после изменения типа.*

#### Решение

Файл с программой: [10/main.py](10/main.py).

Код программы:
```python
import math


class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"Point({self.x}, {self.y})"


class Rectangle:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return f"Rectangle({self.p1}, {self.p2})"


def area(self):
    width = abs(self.p2.x - self.p1.x)
    height = abs(self.p1.y - self.p2.y)
    return width * height


Rectangle.area = area


class Segment:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return f"Segment({self.p1}, {self.p2})"

    def length(self):
        dx = self.p2.x - self.p1.x
        dy = self.p2.y - self.p1.y
        return math.hypot(dx, dy)


seg = Segment(Point(0, 0), Point(3, 4))
print("seg:", seg, "length:", seg.length())

obj = Rectangle(Point(1, 5), Point(4, 1))
print("before:", obj, "type:", type(obj), "area:", obj.area())

obj.__class__ = Segment
print("after:", obj, "type:", type(obj), "length:", obj.length())
print("has area after change:", hasattr(obj, "area"))
```

#### Скриншот работы программы

![Скриншот работы программы 10](10/screenshot.png)

#### Вывод программы

```
seg: Segment(Point(0, 0), Point(3, 4)) length: 5.0
before: Rectangle(Point(1, 5), Point(4, 1)) type: <class '__main__.Rectangle'> area: 12
after: Segment(Point(1, 5), Point(4, 1)) type: <class '__main__.Segment'> length: 5.0
has area after change: False
```

#### Объяснение

Поскольку поля обоих классов называются одинаково (`p1` и `p2`), присваивание `obj.__class__ = Segment` переключает ссылку класса экземпляра `obj` на класс `Segment`. После этого объект `obj` сохраняет свои данные из `__dict__`, но начинает использовать методы нового класса: метод `__str__` форматирует его как `Segment`, становится доступным метод `length()`, а метод `area()` класса `Rectangle` перестает быть доступным (`hasattr(obj, "area")` возвращает `False`).


### Дополнительное задание 1 (20)
*Напишите на языке С++ класс matrix для работы с матрицами квадратного вида. Напишите методы для нахождения определителя матрицы, для сложения и умножения матриц, для умножения матрицы на число.*

#### Решение

Файл с программой: [extra01/main.cpp](extra01/main.cpp).

Класс `matrix` хранит размерность `n` и квадратную таблицу значений типа `double`. В классе реализованы:
* конструкторы по размеру матрицы и по двумерному списку значений;
* метод `add` и перегрузка оператора `+` для сложения матриц одинакового размера;
* метод `multiply(double scalar)` и оператор `*` для умножения матрицы на число;
* метод `multiply(const matrix &other)` и оператор `*` для умножения двух квадратных матриц;
* метод `determinant()` для вычисления определителя матрицы любого порядка методом Гаусса с частичным выбором ведущего элемента;
* метод `print()` для форматированного вывода матрицы.

Код программы:
```cpp
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <stdexcept>

class matrix {
private:
    size_t n;
    std::vector<std::vector<double>> data;

public:
    matrix(size_t size, double fill = 0.0) : n(size), data(size, std::vector<double>(size, fill)) {}

    matrix(const std::vector<std::vector<double>> &values) : n(values.size()), data(values) {
        for (size_t i = 0; i < n; ++i) {
            if (data[i].size() != n)
                throw std::invalid_argument("Matrix must be square");
        }
    }

    size_t size() const {
        return n;
    }

    double at(size_t i, size_t j) const {
        return data[i][j];
    }

    void set(size_t i, size_t j, double val) {
        data[i][j] = val;
    }

    matrix add(const matrix &other) const {
        if (n != other.n)
            throw std::invalid_argument("Matrix sizes must match");
        matrix res(n);
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                res.data[i][j] = data[i][j] + other.data[i][j];
            }
        }
        return res;
    }

    matrix multiply(double scalar) const {
        matrix res(n);
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                res.data[i][j] = data[i][j] * scalar;
            }
        }
        return res;
    }

    matrix multiply(const matrix &other) const {
        if (n != other.n)
            throw std::invalid_argument("Matrix sizes must match");
        matrix res(n, 0.0);
        for (size_t i = 0; i < n; ++i) {
            for (size_t k = 0; k < n; ++k) {
                for (size_t j = 0; j < n; ++j) {
                    res.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return res;
    }

    matrix operator+(const matrix &other) const {
        return add(other);
    }

    matrix operator*(double scalar) const {
        return multiply(scalar);
    }

    matrix operator*(const matrix &other) const {
        return multiply(other);
    }

    double determinant() const {
        if (n == 0)
            return 1.0;
        std::vector<std::vector<double>> m = data;
        double det = 1.0;
        for (size_t i = 0; i < n; ++i) {
            size_t pivot = i;
            for (size_t row = i + 1; row < n; ++row) {
                if (std::abs(m[row][i]) > std::abs(m[pivot][i]))
                    pivot = row;
            }
            if (std::abs(m[pivot][i]) < 1e-12)
                return 0.0;
            if (pivot != i) {
                std::swap(m[i], m[pivot]);
                det = -det;
            }
            det *= m[i][i];
            for (size_t row = i + 1; row < n; ++row) {
                double factor = m[row][i] / m[i][i];
                for (size_t col = i; col < n; ++col) {
                    m[row][col] -= factor * m[i][col];
                }
            }
        }
        return det;
    }

    void print() const {
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                std::cout << std::setw(8) << data[i][j];
            }
            std::cout << std::endl;
        }
    }
};

int main() {
    matrix A({
        {2, 1, 3},
        {0, -1, 4},
        {5, 2, 0}
    });

    matrix B({
        {1, 0, -2},
        {3, 4, 1},
        {-1, 2, 5}
    });

    std::cout << "Matrix A:" << std::endl;
    A.print();
    std::cout << "det(A) = " << A.determinant() << std::endl << std::endl;

    std::cout << "Matrix B:" << std::endl;
    B.print();
    std::cout << "det(B) = " << B.determinant() << std::endl << std::endl;

    matrix C = A + B;
    std::cout << "A + B:" << std::endl;
    C.print();
    std::cout << std::endl;

    matrix D = A * B;
    std::cout << "A * B:" << std::endl;
    D.print();
    std::cout << std::endl;

    matrix E = A * 2.5;
    std::cout << "A * 2.5:" << std::endl;
    E.print();

    return 0;
}
```

#### Скриншот работы программы

![Скриншот работы программы extra01](extra01/screenshot.png)

#### Вывод программы

```
Matrix A:
       2       1       3
       0      -1       4
       5       2       0
det(A) = 19

Matrix B:
       1       0      -2
       3       4       1
      -1       2       5
det(B) = -2

A + B:
       3       1       1
       3       3       5
       4       4       5

A * B:
       2      10      12
      -7       4      19
      11       8      -8

A * 2.5:
       5     2.5     7.5
       0    -2.5      10
    12.5       5       0
```
