# OOP_lab5

## Структура проекта

Проект организован в виде плоской структуры каталогов: все исходные файлы, заголовочные файлы и конфигурация сборки находятся в корневой директории.

```text
OOP_lab5/
├── CMakeLists.txt
├── README.md
├── main.cpp
├── gtests.cpp
├── BinaryTree.h
├── BinaryTree.cpp
├── Node.h
├── Node.cpp
├── Product.h
├── Product.cpp
├── Criteria.h
├── Criteria.cpp
├── Selection.h
└── Selection.cpp
```

### Назначение файлов

- `CMakeLists.txt` — конфигурация сборки проекта с помощью CMake.
- `README.md` — описание проекта, структуры каталогов и инструкций по сборке.
- `main.cpp` — точка входа основного приложения.
- `gtests.cpp` — модульные тесты с использованием Google Test.
- `BinaryTree.h`, `BinaryTree.cpp` — интерфейс и реализация бинарного дерева поиска.
- `Node.h`, `Node.cpp` — интерфейс и реализация узла дерева.
- `Product.h`, `Product.cpp` — класс товара и его свойства.
- `Criteria.h`, `Criteria.cpp` — интерфейс и реализации критериев отбора.
- `Selection.h`, `Selection.cpp` — класс для хранения результатов выборки с использованием `std::weak_ptr`.

Каталог `build/` создаётся автоматически при конфигурации CMake и содержит промежуточные файлы сборки и исполняемые программы.